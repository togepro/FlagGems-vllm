// Copyright 2026 FlagOS Contributors
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
//
// Auto-generated standalone Ascend 910C Bare-CCE kernel for ple_gate (generic_bf16).
// Target: dav-2201-bare (--cce-aicore-arch=dav-c220-vec), block_dim=48.
// Provenance: FlagEvoCompiler CakeIR commit b4ad1d83.

// cake-verify: L1=PASS, L2=SKIPPED verification_scope=static dynamic_replay=skipped
// CAKE Bare-CCE (dav-c220-vec): compile with --cce-auto-sync=off for manual sync
#include "kernel_operator.h"
#ifndef __host__
#if defined(__has_attribute)
#if __has_attribute(cce_host)
#define __host__ __attribute__((cce_host))
#else
#define __host__
#endif
#else
#define __host__
#endif
#endif
#include <cmath>
#include <stdint.h>

template <class T, class U>
__host__ __aicore__ inline auto scalar_min(T a, U b) { return a < b ? a : b; }

template <class T, class U>
__host__ __aicore__ inline auto scalar_max(T a, U b) { return a > b ? a : b; }

template <class T, class U>
__host__ __aicore__ inline auto floor_div(T a, U b) {
    auto q = a / b;
    auto r = a % b;
    return q - (r != 0 && ((r < 0) != (b < 0)));
}

template <class T, class U>
__host__ __aicore__ inline auto floor_mod(T a, U b) {
    return a - floor_div(a, b) * b;
}

template <class T, class U>
__host__ __aicore__ inline T shift_left(T a, U b) {
    return static_cast<T>(static_cast<uint64_t>(a) << b);
}


extern "C" __attribute__((weak)) const char* cake_target_pins() { return "e2e51d76eb30785cba3b4fc2750d926e6abe9b41af2ddb0da5723206ed944bbd:a8706c21bee8d836bd0586f24c59054e8607adc674bbb353de15064e1743f016"; }

extern "C" __global__ __vector__ __aicore__ void ple_gate_generic_bf16_maxh4096(int32_t T, int32_t HC, int32_t H, float eps, GM_ADDR key, GM_ADDR query, GM_ADDR value, GM_ADDR kw, GM_ADDR qw, GM_ADDR cw, GM_ADDR gated, GM_ADDR normalized) {
    using namespace AscendC;
    KERNEL_TASK_TYPE_DEFAULT(KERNEL_TYPE_AIV_ONLY);
#if defined(__CCE_AICORE__) && !defined(__DAV_C220_VEC__) && !(defined(__CCE_AICORE_ENABLE_MIX__) && __CCE_AICORE__ == 220)
#error "Pure-AIV dav-2201-bare kernel 'ple_gate_generic_bf16_maxh4096' requires --cce-aicore-arch=dav-c220-vec (or --npu-arch=dav-2201)"
#endif
    if ASCEND_IS_AIV {
        set_mask_norm();
        const int32_t block = GetBlockIdx();
        const int32_t sub = 0;
        const int32_t group = block;
        const int32_t rank = 0;
        // AIV:0 Vector/fill on V
        {
            __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2176))));
            set_vector_mask(0x0ULL, 0xFFULL);
            vector_dup(_dst + (0), static_cast<float>(1.0f), 1, 1, 1, 8, 8);
        }
        // AIV:1 Vector/fill on V
        {
            __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2048))));
            vector_dup(_dst + (0), static_cast<float>(0.0f), 1, 1, 1, 8, 8);
        }
        // AIV:2 Vector/fill on V
        {
            __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2080))));
            vector_dup(_dst + (0), static_cast<float>(0.0f), 1, 1, 1, 8, 8);
        }
        // AIV:3 Vector/fill on V
        {
            __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2112))));
            vector_dup(_dst + (0), static_cast<float>(0.0f), 1, 1, 1, 8, 8);
        }
        // AIV:4 Vector/fill on V
        {
            __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2144))));
            vector_dup(_dst + (0), static_cast<float>(0.0f), 1, 1, 1, 8, 8);
        }
        // AIV:5 Vector/fill on V
        {
            __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2304))));
            vector_dup(_dst + (0), static_cast<float>(static_cast<float>(H)), 1, 1, 1, 8, 8);
        }
        // AIV:6 Barrier on V
        {
            pipe_barrier(PIPE_V);
        }
        // AIV:7 Vector/div on V
        {
            __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2336))));
            __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2176))));
            __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2304))));
            vdiv(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
        }
        // AIV:8 Vector/sqrt on V
        {
            __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2368))));
            __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2304))));
            vsqrt(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
        }
        // AIV:9 Barrier on V
        {
            pipe_barrier(PIPE_V);
        }
        // AIV:10 Vector/div on V
        {
            __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2368))));
            __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2176))));
            __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2368))));
            vdiv(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
        }
        // AIV:11 Barrier on V
        {
            pipe_barrier(PIPE_V);
        }
        const int32_t _stop_0 = T;
        const int32_t _step_0 = static_cast<int32_t>(48);
        for (int32_t t = block; (_step_0 > 0 ? t < _stop_0 : t > _stop_0); t += _step_0) {
            const int32_t _stop_1 = HC;
            const int32_t _step_1 = static_cast<int32_t>(1);
            for (int32_t s = static_cast<int32_t>(0); (_step_1 > 0 ? s < _stop_1 : s > _stop_1); s += _step_1) {
                // AIV:12.0.0 GM->UB/pad on MTE2
                {
                    bfloat16_t _pv = static_cast<bfloat16_t>(0.0f);
                    uint16_t _pvb = 0u;
                    __builtin_memcpy(&_pvb, &_pv, 2);
                    set_mov_pad_val(static_cast<uint64_t>(_pvb));
                    copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(key + (((static_cast<int64_t>(t) * static_cast<int64_t>((HC * H))) + (static_cast<int64_t>(s) * static_cast<int64_t>(H))) * 16 / 8)), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(H) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>((((32u - (static_cast<uint32_t>((static_cast<int64_t>(H) * 2)) & 31u)) & 31u) / 2u)), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                }
                // AIV:12.0.1 GM->UB/pad on MTE2
                {
                    bfloat16_t _pv = static_cast<bfloat16_t>(0.0f);
                    uint16_t _pvb = 0u;
                    __builtin_memcpy(&_pvb, &_pv, 2);
                    set_mov_pad_val(static_cast<uint64_t>(_pvb));
                    copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(8192 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(query + (((static_cast<int64_t>(t) * static_cast<int64_t>((HC * H))) + (static_cast<int64_t>(s) * static_cast<int64_t>(H))) * 16 / 8)), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(H) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>((((32u - (static_cast<uint32_t>((static_cast<int64_t>(H) * 2)) & 31u)) & 31u) / 2u)), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                }
                // AIV:12.0.2 GM->UB/pad on MTE2
                {
                    bfloat16_t _pv = static_cast<bfloat16_t>(0.0f);
                    uint16_t _pvb = 0u;
                    __builtin_memcpy(&_pvb, &_pv, 2);
                    set_mov_pad_val(static_cast<uint64_t>(_pvb));
                    copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(16384 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(value + (((static_cast<int64_t>(t) * static_cast<int64_t>(H))) * 16 / 8)), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(H) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>((((32u - (static_cast<uint32_t>((static_cast<int64_t>(H) * 2)) & 31u)) & 31u) / 2u)), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                }
                // AIV:12.0.3 GM->UB/pad on MTE2
                {
                    bfloat16_t _pv = static_cast<bfloat16_t>(0.0f);
                    uint16_t _pvb = 0u;
                    __builtin_memcpy(&_pvb, &_pv, 2);
                    set_mov_pad_val(static_cast<uint64_t>(_pvb));
                    copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(24576 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(kw + (((static_cast<int64_t>(s) * static_cast<int64_t>(H))) * 16 / 8)), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(H) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>((((32u - (static_cast<uint32_t>((static_cast<int64_t>(H) * 2)) & 31u)) & 31u) / 2u)), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                }
                // AIV:12.0.4 GM->UB/pad on MTE2
                {
                    bfloat16_t _pv = static_cast<bfloat16_t>(0.0f);
                    uint16_t _pvb = 0u;
                    __builtin_memcpy(&_pvb, &_pv, 2);
                    set_mov_pad_val(static_cast<uint64_t>(_pvb));
                    copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(32768 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(qw + (((static_cast<int64_t>(s) * static_cast<int64_t>(H))) * 16 / 8)), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(H) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>((((32u - (static_cast<uint32_t>((static_cast<int64_t>(H) * 2)) & 31u)) & 31u) / 2u)), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                }
                // AIV:12.0.5 GM->UB/pad on MTE2
                {
                    bfloat16_t _pv = static_cast<bfloat16_t>(0.0f);
                    uint16_t _pvb = 0u;
                    __builtin_memcpy(&_pvb, &_pv, 2);
                    set_mov_pad_val(static_cast<uint64_t>(_pvb));
                    copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(cw + (((static_cast<int64_t>(s) * static_cast<int64_t>(H))) * 16 / 8)), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(H) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>((((32u - (static_cast<uint32_t>((static_cast<int64_t>(H) * 2)) & 31u)) & 31u) / 2u)), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                }
                // AIV:12.0.6 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:12.0.7 WaitFlag on V
                {
                    wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:12.0.8 Vector/fill on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vector_dup(_dst + (0), static_cast<float>(0.0f), 64, 1, 1, 8, 8);
                }
                // AIV:12.0.9 Vector/fill on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(82176 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    vector_dup(_dst + (0), static_cast<float>(0.0f), 64, 1, 1, 8, 8);
                }
                // AIV:12.0.10 Vector/fill on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    vector_dup(_dst + (0), static_cast<float>(0.0f), 64, 1, 1, 8, 8);
                }
                // AIV:12.0.11 Vector/fill on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(98816 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    vector_dup(_dst + (0), static_cast<float>(0.0f), 64, 1, 1, 8, 8);
                }
                // AIV:12.0.12 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.13 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vconv_bf162f32(_dst, _src, 1, 1, 1, 8, 4);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.14 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(82176 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(8192 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vconv_bf162f32(_dst, _src, 1, 1, 1, 8, 4);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.15 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(16384 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vconv_bf162f32(_dst, _src, 1, 1, 1, 8, 4);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.16 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.17 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(98816 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vmul(_dst, _s0, _s1, 1, 1, 1, 1, 8, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.18 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.19 Reduce/sum on V
                {
                    auto _in = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(98816 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    auto _out = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2144))));
                    auto _work = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcadd(_work + 0, _in + 0, 64, 1, 1, 8, 0);
                    pipe_barrier(PIPE_V);
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcadd(_out + 0, _work + 0, 1, 1, 1, 8, 0);
                }
                // AIV:12.0.20 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.21 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2144))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2144))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2336))));
                    set_vector_mask(0x0ULL, 0xFFULL);
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:12.0.22 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(98816 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(24576 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vconv_bf162f32(_dst, _src, 1, 1, 1, 8, 4);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.23 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(147712 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(32768 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vconv_bf162f32(_dst, _src, 1, 1, 1, 8, 4);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.24 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.25 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(98816 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(98816 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vadds(_dst, _src, static_cast<float>(1.0f), 1, 1, 1, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.26 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(147712 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(147712 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vadds(_dst, _src, static_cast<float>(1.0f), 1, 1, 1, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.27 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.28 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(147712 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(98816 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(147712 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vmul(_dst, _s0, _s1, 1, 1, 1, 1, 8, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.29 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.30 Vector/fill on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(98816 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vector_dup(_dst + (0), static_cast<float>(0.0f), 64, 1, 1, 8, 8);
                }
                // AIV:12.0.31 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.32 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(98816 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(82176 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vmul(_dst, _s0, _s1, 1, 1, 1, 1, 8, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.33 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.34 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(98816 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(98816 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(147712 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vmul(_dst, _s0, _s1, 1, 1, 1, 1, 8, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.35 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vmul(_dst, _s0, _s1, 1, 1, 1, 1, 8, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.36 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(82176 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(82176 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(82176 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vmul(_dst, _s0, _s1, 1, 1, 1, 1, 8, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.37 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.38 Reduce/sum on V
                {
                    auto _in = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(98816 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    auto _out = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2112))));
                    auto _work = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcadd(_work + 0, _in + 0, 64, 1, 1, 8, 0);
                    pipe_barrier(PIPE_V);
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcadd(_out + 0, _work + 0, 1, 1, 1, 8, 0);
                }
                // AIV:12.0.39 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.40 Reduce/sum on V
                {
                    auto _in = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    auto _out = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2048))));
                    auto _work = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcadd(_work + 0, _in + 0, 64, 1, 1, 8, 0);
                    pipe_barrier(PIPE_V);
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcadd(_out + 0, _work + 0, 1, 1, 1, 8, 0);
                }
                // AIV:12.0.41 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.42 Reduce/sum on V
                {
                    auto _in = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(82176 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    auto _out = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2080))));
                    auto _work = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcadd(_work + 0, _in + 0, 64, 1, 1, 8, 0);
                    pipe_barrier(PIPE_V);
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcadd(_out + 0, _work + 0, 1, 1, 1, 8, 0);
                }
                // AIV:12.0.43 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.44 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2048))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2048))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2336))));
                    set_vector_mask(0x0ULL, 0xFFULL);
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:12.0.45 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2080))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2080))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2336))));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:12.0.46 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2112))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2112))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2368))));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:12.0.47 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.48 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2048))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2048))));
                    vadds(_dst + (0), _src + (0), static_cast<float>(eps), 1, 1, 1, 8, 8);
                }
                // AIV:12.0.49 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2080))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2080))));
                    vadds(_dst + (0), _src + (0), static_cast<float>(eps), 1, 1, 1, 8, 8);
                }
                // AIV:12.0.50 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.51 Vector/sqrt on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2048))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2048))));
                    vsqrt(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:12.0.52 Vector/sqrt on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2080))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2080))));
                    vsqrt(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:12.0.53 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.54 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2272))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2048))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2080))));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:12.0.55 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.56 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2112))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2112))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2272))));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:12.0.57 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.58 Vector/abs on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2208))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2112))));
                    vabs(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:12.0.59 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.60 Vector/max on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2240))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2208))));
                    vmaxs(_dst + (0), _src + (0), static_cast<float>(1e-30f), 1, 1, 1, 8, 8);
                }
                // AIV:12.0.61 Vector/max on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2272))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2208))));
                    vmaxs(_dst + (0), _src + (0), static_cast<float>(1e-06f), 1, 1, 1, 8, 8);
                }
                // AIV:12.0.62 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.63 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2208))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2112))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2240))));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:12.0.64 Vector/sqrt on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2272))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2272))));
                    vsqrt(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:12.0.65 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.66 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2272))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2208))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2272))));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:12.0.67 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.68 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2272))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2272))));
                    vmuls(_dst + (0), _src + (0), static_cast<float>(-1.0f), 1, 1, 1, 8, 8);
                }
                // AIV:12.0.69 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.70 Vector/exp on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2272))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2272))));
                    vexp(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:12.0.71 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.72 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2272))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2272))));
                    vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 1, 1, 1, 8, 8);
                }
                // AIV:12.0.73 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.74 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2208))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2176))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2272))));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:12.0.75 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.76 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2240))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2208))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2208))));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:12.0.77 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.78 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2240))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2240))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2144))));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:12.0.79 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.80 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2240))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2240))));
                    vadds(_dst + (0), _src + (0), static_cast<float>(eps), 1, 1, 1, 8, 8);
                }
                // AIV:12.0.81 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.82 Vector/sqrt on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2240))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2240))));
                    vsqrt(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:12.0.83 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.84 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2240))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2208))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2240))));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:12.0.85 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_S, EVENT_ID5);
                }
                // AIV:12.0.86 WaitFlag on S
                {
                    wait_flag(PIPE_V, PIPE_S, EVENT_ID5);
                }
                // AIV:12.0.87 Read on S
                float g_val = *(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2208)))));
                // AIV:12.0.88 Read on S
                float sc_val = *(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(49152 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2240)))));
                // AIV:12.0.89 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(147712 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vconv_bf162f32(_dst, _src, 1, 1, 1, 8, 4);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.90 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vmuls(_dst, _src, static_cast<float>(g_val), 1, 1, 1, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.91 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(98816 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vmuls(_dst, _src, static_cast<float>(sc_val), 1, 1, 1, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.92 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.93 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(147712 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(147712 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vadds(_dst, _src, static_cast<float>(1.0f), 1, 1, 1, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.94 Vector/cast on V
                {
                    __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(164352 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vconv_f322bf16r(_dst, _src, 1, 1, 1, 4, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.95 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.96 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(82176 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(98816 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(147712 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vmul(_dst, _s0, _s1, 1, 1, 1, 1, 8, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.97 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:12.0.98 Vector/cast on V
                {
                    __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172544 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(82176 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(H);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vconv_f322bf16r(_dst, _src, 1, 1, 1, 4, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:12.0.99 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                }
                // AIV:12.0.100 WaitFlag on MTE3
                {
                    wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                }
                // AIV:12.0.101 UB->GM/pad on MTE3
                {
                    copy_ubuf_to_gm_align_b16(reinterpret_cast<__gm__ bfloat16_t*>(gated + (((static_cast<int64_t>(t) * static_cast<int64_t>((HC * H))) + (static_cast<int64_t>(s) * static_cast<int64_t>(H))) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(164352 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0)), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(H) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                }
                // AIV:12.0.102 UB->GM/pad on MTE3
                {
                    copy_ubuf_to_gm_align_b16(reinterpret_cast<__gm__ bfloat16_t*>(normalized + (((static_cast<int64_t>(t) * static_cast<int64_t>((HC * H))) + (static_cast<int64_t>(s) * static_cast<int64_t>(H))) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172544 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0)), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(H) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                }
                // AIV:12.0.103 SetFlag on MTE3
                {
                    set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
                }
                // AIV:12.0.104 WaitFlag on MTE2
                {
                    wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
                }
            }
        }
        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
    }
}

extern "C" bool check_ple_gate_generic_bf16_maxh4096_scalars(int32_t T, int32_t HC, int32_t H, float eps) {
    return T >= static_cast<int32_t>(1) && T <= static_cast<int32_t>(65536) && HC >= static_cast<int32_t>(1) && HC <= static_cast<int32_t>(8) && H >= static_cast<int32_t>(1) && H <= static_cast<int32_t>(4096) && (eps == 9.999999974752427e-07f) && static_cast<int64_t>((HC * H)) >= static_cast<int64_t>(HC) * static_cast<int64_t>(H) && static_cast<int64_t>(H) >= static_cast<int64_t>(H) * static_cast<int64_t>(static_cast<int32_t>(1)) && static_cast<int64_t>((HC * H)) >= static_cast<int64_t>(HC) * static_cast<int64_t>(H) && static_cast<int64_t>(H) >= static_cast<int64_t>(H) * static_cast<int64_t>(static_cast<int32_t>(1)) && static_cast<int64_t>(H) >= static_cast<int64_t>(H) * static_cast<int64_t>(static_cast<int32_t>(1)) && static_cast<int64_t>(H) >= static_cast<int64_t>(H) * static_cast<int64_t>(static_cast<int32_t>(1)) && static_cast<int64_t>(H) >= static_cast<int64_t>(H) * static_cast<int64_t>(static_cast<int32_t>(1)) && static_cast<int64_t>(H) >= static_cast<int64_t>(H) * static_cast<int64_t>(static_cast<int32_t>(1)) && static_cast<int64_t>((HC * H)) >= static_cast<int64_t>(HC) * static_cast<int64_t>(H) && static_cast<int64_t>(H) >= static_cast<int64_t>(H) * static_cast<int64_t>(static_cast<int32_t>(1)) && static_cast<int64_t>((HC * H)) >= static_cast<int64_t>(HC) * static_cast<int64_t>(H) && static_cast<int64_t>(H) >= static_cast<int64_t>(H) * static_cast<int64_t>(static_cast<int32_t>(1));
}

extern "C" void launch_ple_gate_generic_bf16_maxh4096(int32_t T, int32_t HC, int32_t H, float eps, void* key, void* query, void* value, void* kw, void* qw, void* cw, void* gated, void* normalized, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return;
    if (!check_ple_gate_generic_bf16_maxh4096_scalars(T, HC, H, eps)) return;
    ple_gate_generic_bf16_maxh4096<<<block_dim, nullptr, stream>>>(T, HC, H, eps, static_cast<uint8_t*>(key), static_cast<uint8_t*>(query), static_cast<uint8_t*>(value), static_cast<uint8_t*>(kw), static_cast<uint8_t*>(qw), static_cast<uint8_t*>(cw), static_cast<uint8_t*>(gated), static_cast<uint8_t*>(normalized));
}

extern "C" bool check_launch_ple_gate_generic_bf16_maxh4096(int32_t T, int32_t HC, int32_t H, float eps, void* key, uint64_t key_bytes, void* query, uint64_t query_bytes, void* value, uint64_t value_bytes, void* kw, uint64_t kw_bytes, void* qw, uint64_t qw_bytes, void* cw, uint64_t cw_bytes, void* gated, uint64_t gated_bytes, void* normalized, uint64_t normalized_bytes, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return false;
    if (!check_ple_gate_generic_bf16_maxh4096_scalars(T, HC, H, eps)) return false;
    uint64_t _req_key = ((static_cast<uint64_t>(T) == 0 || static_cast<uint64_t>(HC) == 0 || static_cast<uint64_t>(H) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(T) - 1ULL) * static_cast<uint64_t>((HC * H)) + (static_cast<uint64_t>(HC) - 1ULL) * static_cast<uint64_t>(H) + (static_cast<uint64_t>(H) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_key = reinterpret_cast<uintptr_t>(key);
    if (!_ptr_key || _ptr_key % 32 || key_bytes < _req_key || _req_key > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_key < key_bytes) return false;
    uint64_t _req_query = ((static_cast<uint64_t>(T) == 0 || static_cast<uint64_t>(HC) == 0 || static_cast<uint64_t>(H) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(T) - 1ULL) * static_cast<uint64_t>((HC * H)) + (static_cast<uint64_t>(HC) - 1ULL) * static_cast<uint64_t>(H) + (static_cast<uint64_t>(H) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_query = reinterpret_cast<uintptr_t>(query);
    if (!_ptr_query || _ptr_query % 32 || query_bytes < _req_query || _req_query > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_query < query_bytes) return false;
    uint64_t _req_value = ((static_cast<uint64_t>(T) == 0 || static_cast<uint64_t>(H) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(T) - 1ULL) * static_cast<uint64_t>(H) + (static_cast<uint64_t>(H) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_value = reinterpret_cast<uintptr_t>(value);
    if (!_ptr_value || _ptr_value % 32 || value_bytes < _req_value || _req_value > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_value < value_bytes) return false;
    uint64_t _req_kw = ((static_cast<uint64_t>(HC) == 0 || static_cast<uint64_t>(H) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(HC) - 1ULL) * static_cast<uint64_t>(H) + (static_cast<uint64_t>(H) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_kw = reinterpret_cast<uintptr_t>(kw);
    if (!_ptr_kw || _ptr_kw % 32 || kw_bytes < _req_kw || _req_kw > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_kw < kw_bytes) return false;
    uint64_t _req_qw = ((static_cast<uint64_t>(HC) == 0 || static_cast<uint64_t>(H) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(HC) - 1ULL) * static_cast<uint64_t>(H) + (static_cast<uint64_t>(H) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_qw = reinterpret_cast<uintptr_t>(qw);
    if (!_ptr_qw || _ptr_qw % 32 || qw_bytes < _req_qw || _req_qw > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_qw < qw_bytes) return false;
    uint64_t _req_cw = ((static_cast<uint64_t>(HC) == 0 || static_cast<uint64_t>(H) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(HC) - 1ULL) * static_cast<uint64_t>(H) + (static_cast<uint64_t>(H) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_cw = reinterpret_cast<uintptr_t>(cw);
    if (!_ptr_cw || _ptr_cw % 32 || cw_bytes < _req_cw || _req_cw > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_cw < cw_bytes) return false;
    uint64_t _req_gated = ((static_cast<uint64_t>(T) == 0 || static_cast<uint64_t>(HC) == 0 || static_cast<uint64_t>(H) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(T) - 1ULL) * static_cast<uint64_t>((HC * H)) + (static_cast<uint64_t>(HC) - 1ULL) * static_cast<uint64_t>(H) + (static_cast<uint64_t>(H) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_gated = reinterpret_cast<uintptr_t>(gated);
    if (!_ptr_gated || _ptr_gated % 32 || gated_bytes < _req_gated || _req_gated > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_gated < gated_bytes) return false;
    uint64_t _req_normalized = ((static_cast<uint64_t>(T) == 0 || static_cast<uint64_t>(HC) == 0 || static_cast<uint64_t>(H) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(T) - 1ULL) * static_cast<uint64_t>((HC * H)) + (static_cast<uint64_t>(HC) - 1ULL) * static_cast<uint64_t>(H) + (static_cast<uint64_t>(H) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_normalized = reinterpret_cast<uintptr_t>(normalized);
    if (!_ptr_normalized || _ptr_normalized % 32 || normalized_bytes < _req_normalized || _req_normalized > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_normalized < normalized_bytes) return false;
    if (_ptr_key <= _ptr_gated ? _ptr_gated - _ptr_key < _req_key : _ptr_key - _ptr_gated < _req_gated) return false;
    if (_ptr_key <= _ptr_normalized ? _ptr_normalized - _ptr_key < _req_key : _ptr_key - _ptr_normalized < _req_normalized) return false;
    if (_ptr_query <= _ptr_gated ? _ptr_gated - _ptr_query < _req_query : _ptr_query - _ptr_gated < _req_gated) return false;
    if (_ptr_query <= _ptr_normalized ? _ptr_normalized - _ptr_query < _req_query : _ptr_query - _ptr_normalized < _req_normalized) return false;
    if (_ptr_value <= _ptr_gated ? _ptr_gated - _ptr_value < _req_value : _ptr_value - _ptr_gated < _req_gated) return false;
    if (_ptr_value <= _ptr_normalized ? _ptr_normalized - _ptr_value < _req_value : _ptr_value - _ptr_normalized < _req_normalized) return false;
    if (_ptr_kw <= _ptr_gated ? _ptr_gated - _ptr_kw < _req_kw : _ptr_kw - _ptr_gated < _req_gated) return false;
    if (_ptr_kw <= _ptr_normalized ? _ptr_normalized - _ptr_kw < _req_kw : _ptr_kw - _ptr_normalized < _req_normalized) return false;
    if (_ptr_qw <= _ptr_gated ? _ptr_gated - _ptr_qw < _req_qw : _ptr_qw - _ptr_gated < _req_gated) return false;
    if (_ptr_qw <= _ptr_normalized ? _ptr_normalized - _ptr_qw < _req_qw : _ptr_qw - _ptr_normalized < _req_normalized) return false;
    if (_ptr_cw <= _ptr_gated ? _ptr_gated - _ptr_cw < _req_cw : _ptr_cw - _ptr_gated < _req_gated) return false;
    if (_ptr_cw <= _ptr_normalized ? _ptr_normalized - _ptr_cw < _req_cw : _ptr_cw - _ptr_normalized < _req_normalized) return false;
    if (_ptr_gated <= _ptr_normalized ? _ptr_normalized - _ptr_gated < _req_gated : _ptr_gated - _ptr_normalized < _req_normalized) return false;
    return true;
}
extern "C" bool launch_checked_ple_gate_generic_bf16_maxh4096(int32_t T, int32_t HC, int32_t H, float eps, void* key, uint64_t key_bytes, void* query, uint64_t query_bytes, void* value, uint64_t value_bytes, void* kw, uint64_t kw_bytes, void* qw, uint64_t qw_bytes, void* cw, uint64_t cw_bytes, void* gated, uint64_t gated_bytes, void* normalized, uint64_t normalized_bytes, uint32_t block_dim, void* stream) {
    if (!check_launch_ple_gate_generic_bf16_maxh4096(T, HC, H, eps, key, key_bytes, query, query_bytes, value, value_bytes, kw, kw_bytes, qw, qw_bytes, cw, cw_bytes, gated, gated_bytes, normalized, normalized_bytes, block_dim, stream)) return false;
    ple_gate_generic_bf16_maxh4096<<<block_dim, nullptr, stream>>>(T, HC, H, eps, static_cast<uint8_t*>(key), static_cast<uint8_t*>(query), static_cast<uint8_t*>(value), static_cast<uint8_t*>(kw), static_cast<uint8_t*>(qw), static_cast<uint8_t*>(cw), static_cast<uint8_t*>(gated), static_cast<uint8_t*>(normalized));
    return true;
}
