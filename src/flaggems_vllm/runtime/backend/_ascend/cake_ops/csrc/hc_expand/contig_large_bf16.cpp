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
// Auto-generated standalone Ascend 910C Bare-CCE kernel for hc_expand (contig_large_bf16).
// Target: dav-2201-bare (--cce-aicore-arch=dav-c220-vec), block_dim=48.
// Provenance: FlagEvoCompiler CakeIR commit 9536a52e.

// cake-verify: L1=PASS, L2=SKIPPED verification_scope=static dynamic_replay=skipped
// CAKE Bare-CCE (dav-c220-vec): compile with --cce-auto-sync=off for manual sync
#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 2201
#ifndef __NPU_DEVICE__
#define __NPU_DEVICE__ 1
#endif
#ifndef L2_CACHE_HINT
#define L2_CACHE_HINT 1
#endif
#endif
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

extern "C" __global__ __vector__ __aicore__ void hc_direct_bf16_h5120_c4_s2_r4_con_2d_DN(int32_t M, GM_ADDR x, GM_ADDR out) {
    using namespace AscendC;
    KERNEL_TASK_TYPE_DEFAULT(KERNEL_TYPE_AIV_ONLY);
#if defined(__CCE_AICORE__) && !defined(__DAV_C220_VEC__) && !(defined(__CCE_AICORE_ENABLE_MIX__) && __CCE_AICORE__ == 220)
#error "Pure-AIV dav-2201-bare kernel 'hc_direct_bf16_h5120_c4_s2_r4_con_2d_DN' requires --cce-aicore-arch=dav-c220-vec (or --npu-arch=dav-2201)"
#endif
    if ASCEND_IS_AIV {
        set_mask_norm();
        const uintptr_t _cake_l2_off_disable = reinterpret_cast<uintptr_t>(AscendC::L2CacheAlter<uint8_t, AscendC::CacheRwMode::READ>(reinterpret_cast<__gm__ uint8_t*>(static_cast<uintptr_t>(0)), AscendC::CacheMode::CACHE_MODE_DISABLE));
        const int32_t block = GetBlockIdx();
        const int32_t sub = 0;
        const int32_t group = block;
        const int32_t rank = 0;
        // AIV:0 Bind on S
        int32_t chunk = floor_div(((M + static_cast<int32_t>(48)) - static_cast<int32_t>(1)), static_cast<int32_t>(48));
        // AIV:1 Bind on S
        int32_t r0 = scalar_min(M, (block * chunk));
        // AIV:2 Bind on S
        int32_t r1 = scalar_min(M, (r0 + chunk));
        // AIV:3 Bind on S
        int32_t cnt = scalar_max(static_cast<int32_t>(0), (r1 - r0));
        // AIV:4 Bind on S
        int32_t n_full = floor_div(cnt, static_cast<int32_t>(8));
        // AIV:5 Bind on S
        int32_t rem_start = (r0 + (n_full * static_cast<int32_t>(8)));
        // AIV:6 SetFlag on MTE3
        {
            set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
        }
        // AIV:7 SetFlag on MTE3
        {
            set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID1);
        }
        const int32_t _stop_0 = rem_start;
        const int32_t _step_0 = static_cast<int32_t>(8);
        for (int32_t base = r0; (_step_0 > 0 ? base < _stop_0 : base > _stop_0); base += _step_0) {
            // AIV:8.0 WaitFlag on MTE2
            {
                wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:8.1 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(x + (((static_cast<int64_t>((base + static_cast<int32_t>(0))) * 5120)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 1280, 0, 0);
            }
            // AIV:8.2 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
            }
            // AIV:8.3 WaitFlag on MTE2
            {
                wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID1);
            }
            // AIV:8.4 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(x + (((static_cast<int64_t>((base + static_cast<int32_t>(4))) * 5120)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 1280, 0, 0);
            }
            // AIV:8.5 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_MTE3, EVENT_ID1);
            }
            // AIV:8.6 WaitFlag on MTE3
            {
                wait_flag(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
            }
            // AIV:8.7 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((base + static_cast<int32_t>(0))) * 20480)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 4, 320, 0, 960);
            }
            // AIV:8.8 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((base + static_cast<int32_t>(0))) * 20480) + (static_cast<int64_t>(static_cast<int32_t>(5120)) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 4, 320, 0, 960);
            }
            // AIV:8.9 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((base + static_cast<int32_t>(0))) * 20480) + (static_cast<int64_t>(static_cast<int32_t>(10240)) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 4, 320, 0, 960);
            }
            // AIV:8.10 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((base + static_cast<int32_t>(0))) * 20480) + (static_cast<int64_t>(static_cast<int32_t>(15360)) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 4, 320, 0, 960);
            }
            // AIV:8.11 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:8.12 WaitFlag on MTE3
            {
                wait_flag(PIPE_MTE2, PIPE_MTE3, EVENT_ID1);
            }
            // AIV:8.13 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((base + static_cast<int32_t>(4))) * 20480)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 4, 320, 0, 960);
            }
            // AIV:8.14 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((base + static_cast<int32_t>(4))) * 20480) + (static_cast<int64_t>(static_cast<int32_t>(5120)) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 4, 320, 0, 960);
            }
            // AIV:8.15 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((base + static_cast<int32_t>(4))) * 20480) + (static_cast<int64_t>(static_cast<int32_t>(10240)) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 4, 320, 0, 960);
            }
            // AIV:8.16 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((base + static_cast<int32_t>(4))) * 20480) + (static_cast<int64_t>(static_cast<int32_t>(15360)) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 4, 320, 0, 960);
            }
            // AIV:8.17 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID1);
            }
        }
        // AIV:9 WaitFlag on MTE2
        {
            wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
        }
        // AIV:10 WaitFlag on MTE2
        {
            wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID1);
        }
        // AIV:11 Bind on S
        int32_t rem_cnt = (r1 - rem_start);
        // AIV:12 Bind on S
        int32_t p2_cnt = floor_div(rem_cnt, static_cast<int32_t>(2));
        // AIV:13 Bind on S
        int32_t p2_end = (rem_start + (p2_cnt * static_cast<int32_t>(2)));
        // AIV:14 SetFlag on MTE3
        {
            set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID2);
        }
        // AIV:15 SetFlag on MTE3
        {
            set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID3);
        }
        const int32_t _stop_1 = p2_end;
        const int32_t _step_1 = static_cast<int32_t>(2);
        for (int32_t pr = rem_start; (_step_1 > 0 ? pr < _stop_1 : pr > _stop_1); pr += _step_1) {
            // AIV:16.0 WaitFlag on MTE2
            {
                wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID2);
            }
            // AIV:16.1 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(x + (((static_cast<int64_t>((pr + static_cast<int32_t>(0))) * 5120)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 320, 0, 0);
            }
            // AIV:16.2 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_MTE3, EVENT_ID2);
            }
            // AIV:16.3 WaitFlag on MTE2
            {
                wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID3);
            }
            // AIV:16.4 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(x + (((static_cast<int64_t>((pr + static_cast<int32_t>(1))) * 5120)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 320, 0, 0);
            }
            // AIV:16.5 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_MTE3, EVENT_ID3);
            }
            // AIV:16.6 WaitFlag on MTE3
            {
                wait_flag(PIPE_MTE2, PIPE_MTE3, EVENT_ID2);
            }
            // AIV:16.7 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((pr + static_cast<int32_t>(0))) * 20480)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 1, 320, 0, 0);
            }
            // AIV:16.8 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((pr + static_cast<int32_t>(0))) * 20480) + (static_cast<int64_t>(static_cast<int32_t>(5120)) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 1, 320, 0, 0);
            }
            // AIV:16.9 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((pr + static_cast<int32_t>(0))) * 20480) + (static_cast<int64_t>(static_cast<int32_t>(10240)) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 1, 320, 0, 0);
            }
            // AIV:16.10 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((pr + static_cast<int32_t>(0))) * 20480) + (static_cast<int64_t>(static_cast<int32_t>(15360)) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 1, 320, 0, 0);
            }
            // AIV:16.11 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID2);
            }
            // AIV:16.12 WaitFlag on MTE3
            {
                wait_flag(PIPE_MTE2, PIPE_MTE3, EVENT_ID3);
            }
            // AIV:16.13 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((pr + static_cast<int32_t>(1))) * 20480)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 1, 320, 0, 0);
            }
            // AIV:16.14 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((pr + static_cast<int32_t>(1))) * 20480) + (static_cast<int64_t>(static_cast<int32_t>(5120)) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 1, 320, 0, 0);
            }
            // AIV:16.15 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((pr + static_cast<int32_t>(1))) * 20480) + (static_cast<int64_t>(static_cast<int32_t>(10240)) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 1, 320, 0, 0);
            }
            // AIV:16.16 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>((pr + static_cast<int32_t>(1))) * 20480) + (static_cast<int64_t>(static_cast<int32_t>(15360)) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 1, 320, 0, 0);
            }
            // AIV:16.17 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID3);
            }
        }
        // AIV:17 WaitFlag on MTE2
        {
            wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID2);
        }
        // AIV:18 WaitFlag on MTE2
        {
            wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID3);
        }
        const int32_t _stop_2 = r1;
        const int32_t _step_2 = static_cast<int32_t>(1);
        for (int32_t tr = p2_end; (_step_2 > 0 ? tr < _stop_2 : tr > _stop_2); tr += _step_2) {
            // AIV:19.0 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(x + (((static_cast<int64_t>(tr) * 5120)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 320, 0, 0);
            }
            // AIV:19.1 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_MTE3, EVENT_ID4);
            }
            // AIV:19.2 WaitFlag on MTE3
            {
                wait_flag(PIPE_MTE2, PIPE_MTE3, EVENT_ID4);
            }
            // AIV:19.3 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>(tr) * 20480)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 1, 320, 0, 0);
            }
            // AIV:19.4 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>(tr) * 20480) + (static_cast<int64_t>(static_cast<int32_t>(5120)) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 1, 320, 0, 0);
            }
            // AIV:19.5 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>(tr) * 20480) + (static_cast<int64_t>(static_cast<int32_t>(10240)) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 1, 320, 0, 0);
            }
            // AIV:19.6 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>(tr) * 20480) + (static_cast<int64_t>(static_cast<int32_t>(15360)) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0)), 0, 1, 320, 0, 0);
            }
            // AIV:19.7 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID4);
            }
            // AIV:19.8 WaitFlag on MTE2
            {
                wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID4);
            }
        }
    }
}

extern "C" bool check_hc_direct_bf16_h5120_c4_s2_r4_con_2d_DN_scalars(int32_t M) {
    return M >= static_cast<int32_t>(1) && M <= static_cast<int32_t>(131072);
}

extern "C" void launch_hc_direct_bf16_h5120_c4_s2_r4_con_2d_DN(int32_t M, void* x, void* out, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return;
    if (!check_hc_direct_bf16_h5120_c4_s2_r4_con_2d_DN_scalars(M)) return;
    hc_direct_bf16_h5120_c4_s2_r4_con_2d_DN<<<block_dim, nullptr, stream>>>(M, static_cast<uint8_t*>(x), static_cast<uint8_t*>(out));
}

extern "C" bool check_launch_hc_direct_bf16_h5120_c4_s2_r4_con_2d_DN(int32_t M, void* x, uint64_t x_bytes, void* out, uint64_t out_bytes, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return false;
    if (!check_hc_direct_bf16_h5120_c4_s2_r4_con_2d_DN_scalars(M)) return false;
    uint64_t _req_x = ((static_cast<uint64_t>(M) == 0 || static_cast<uint64_t>(static_cast<int32_t>(5120)) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(M) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(5120)) + (static_cast<uint64_t>(static_cast<int32_t>(5120)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_x = reinterpret_cast<uintptr_t>(x);
    if (!_ptr_x || _ptr_x % 32 || x_bytes < _req_x || _req_x > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_x < x_bytes) return false;
    uint64_t _req_out = ((static_cast<uint64_t>(M) == 0 || static_cast<uint64_t>(static_cast<int32_t>(20480)) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(M) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(20480)) + (static_cast<uint64_t>(static_cast<int32_t>(20480)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_out = reinterpret_cast<uintptr_t>(out);
    if (!_ptr_out || _ptr_out % 32 || out_bytes < _req_out || _req_out > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_out < out_bytes) return false;
    if (_ptr_x <= _ptr_out ? _ptr_out - _ptr_x < _req_x : _ptr_x - _ptr_out < _req_out) return false;
    return true;
}
extern "C" bool launch_checked_hc_direct_bf16_h5120_c4_s2_r4_con_2d_DN(int32_t M, void* x, uint64_t x_bytes, void* out, uint64_t out_bytes, uint32_t block_dim, void* stream) {
    if (!check_launch_hc_direct_bf16_h5120_c4_s2_r4_con_2d_DN(M, x, x_bytes, out, out_bytes, block_dim, stream)) return false;
    hc_direct_bf16_h5120_c4_s2_r4_con_2d_DN<<<block_dim, nullptr, stream>>>(M, static_cast<uint8_t*>(x), static_cast<uint8_t*>(out));
    return true;
}
