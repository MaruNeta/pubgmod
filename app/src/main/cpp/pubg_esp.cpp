#include <jni.h>
#include <android/log.h>
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>
#include <string>
#include <vector>
#include <cmath>
#include <thread>
#include <mutex>
#define LOG_TAG "PUBG_ESP"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
constexpr uintptr_t OFFSET_GWORLD = 0x0;
constexpr uintptr_t OFFSET_ULEVEL = 0x30;
constexpr uintptr_t OFFSET_LOCALPLAYER = 0x38;
constexpr uintptr_t OFFSET_ACTORS = 0x40;
constexpr uintptr_t OFFSET_ACTOR_COUNT = 0x48;
constexpr uintptr_t OFFSET_PLAYER_NAME = 0x4A0;
constexpr uintptr_t OFFSET_HEALTH = 0x5C0;
constexpr uintptr_t OFFSET_POSITION = 0x1A0;
struct Vec3 { float x, y, z; };
struct Player { std::string name; Vec3 pos; float hp; bool is_visible; };
std::vector<Player> g_players;
std::mutex g_players_mutex;
int g_pid = -1;
uintptr_t g_base = 0;
bool read_mem(uintptr_t addr, void* out, size_t size) {
    if (g_pid <= 0) return false;
    int fd = open("/proc/self/mem", O_RDONLY);
    if (fd < 0) return false;
    ssize_t n = pread(fd, out, size, addr);
    close(fd);
    return n == (ssize_t)size;
}
uintptr_t read_ptr(uintptr_t addr) {
    uintptr_t val = 0;
    read_mem(addr, &val, sizeof(val));
    return val;
}
bool scan_players() {
    std::vector<Player> temp;
    uintptr_t gworld = read_ptr(g_base + OFFSET_GWORLD);
    if (!gworld) return false;
    uintptr_t ulevel = read_ptr(gworld + OFFSET_ULEVEL);
    if (!ulevel) return false;
    uintptr_t actor_array = read_ptr(ulevel + OFFSET_ACTORS);
    int actor_count = 0;
    read_mem(ulevel + OFFSET_ACTOR_COUNT, &actor_count, sizeof(int));
    if (actor_count <= 0 || actor_count > 200) return false;
    Vec3 local_pos{0, 0, 0};
    uintptr_t local_player = read_ptr(ulevel + OFFSET_LOCALPLAYER);
    if (local_player) read_mem(local_player + OFFSET_POSITION, &local_pos, sizeof(Vec3));
    for (int i = 0; i < actor_count; ++i) {
        uintptr_t actor = read_ptr(actor_array + i * sizeof(uintptr_t));
        if (!actor) continue;
        Player p;
        read_mem(actor + OFFSET_PLAYER_NAME, &p.name, sizeof(p.name));
        read_mem(actor + OFFSET_POSITION, &p.pos, sizeof(Vec3));
        read_mem(actor + OFFSET_HEALTH, &p.hp, sizeof(float));
        if (p.hp > 0.0f) { p.is_visible = true; temp.push_back(p); }
    }
    std::lock_guard<std::mutex> lock(g_players_mutex);
    g_players = std::move(temp);
    return true;
}
extern "C" JNIEXPORT void JNICALL Java_com_example_pubgmod_MainActivity_initMod(JNIEnv* env, jobject) {
    g_pid = getpid();
    std::thread([]{ while (true) { scan_players(); std::this_thread::sleep_for(std::chrono::milliseconds(50)); } }).detach();
}
extern "C" JNIEXPORT jint JNICALL Java_com_example_pubgmod_MainActivity_getPlayerCount(JNIEnv* env, jobject) {
    std::lock_guard<std::mutex> lock(g_players_mutex);
    return (jint)g_players.size();
}
