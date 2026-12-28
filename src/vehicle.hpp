#pragma once
namespace arme3d {
struct Vec { float x = 0, y = 0, z = 0; };
inline uint64_t pair(float a, float b) { uint64_t v; float f[2] = {a, b}; memcpy(&v, f, 8); return v; }
inline float number(uint64_t v) { float f; memcpy(&f, &v, 4); return f; }
inline void call(uint64_t id, std::initializer_list<uint64_t> a, uint64_t out[2] = nullptr) { uint64_t r[2] = {}; montage::g_call(id, a.begin(), (int)a.size(), r); if (out) out[0] = r[0], out[1] = r[1]; }
inline Vec vec(uint64_t id, std::initializer_list<uint64_t> a) { uint64_t r[2] = {}; call(id, a, r); float f[4]; memcpy(f, r, 16); return {f[0], f[1], f[2]}; }
}
