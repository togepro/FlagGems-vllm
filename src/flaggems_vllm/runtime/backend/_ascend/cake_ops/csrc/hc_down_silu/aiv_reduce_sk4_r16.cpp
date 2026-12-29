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
// Auto-generated standalone Ascend 910C Bare-CCE kernel for hc_down_silu (aiv_reduce_sk4_r16).
// Target: dav-2201-bare (--cce-aicore-arch=dav-c220-vec), block_dim=48.
// Provenance: FlagEvoCompiler CakeIR commit e247fd7e.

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

extern "C" __global__ __vector__ __aicore__ void hc_down_silu_aiv_reduce_sk4_r16_c64(int32_t M, int32_t WS_M, int32_t N, int32_t RANK, int32_t WIDTH, int32_t WS_STRIDE, int32_t HC, GM_ADDR WS, GM_ADDR O) {
    using namespace AscendC;
    KERNEL_TASK_TYPE_DEFAULT(KERNEL_TYPE_AIV_ONLY);
#if defined(__CCE_AICORE__) && !defined(__DAV_C220_VEC__) && !(defined(__CCE_AICORE_ENABLE_MIX__) && __CCE_AICORE__ == 220)
#error "Pure-AIV dav-2201-bare kernel 'hc_down_silu_aiv_reduce_sk4_r16_c64' requires --cce-aicore-arch=dav-c220-vec (or --npu-arch=dav-2201)"
#endif
    if ASCEND_IS_AIV {
        set_mask_norm();
        const int32_t block = GetBlockIdx();
        const int32_t sub = 0;
        const int32_t group = block;
        const int32_t rank = 0;
        // AIV:0 Bind on S
        float inv_hc = (1.0f / static_cast<float>(HC));
        // AIV:1 Bind on S
        int32_t r_mtiles = floor_div(((M + static_cast<int32_t>(16)) - static_cast<int32_t>(1)), static_cast<int32_t>(16));
        // AIV:2 Bind on S
        int32_t r_ntiles = floor_div(((WIDTH + static_cast<int32_t>(64)) - static_cast<int32_t>(1)), static_cast<int32_t>(64));
        // AIV:3 Bind on S
        int32_t r_total = (r_mtiles * r_ntiles);
        // AIV:4 Bind on S
        int32_t r_my = scalar_max(static_cast<int32_t>(0), floor_div((((r_total - block) + static_cast<int32_t>(48)) - static_cast<int32_t>(1)), static_cast<int32_t>(48)));
        // AIV:5 Bind on S
        int32_t rti_trips = scalar_max(static_cast<int32_t>(0), r_my);
        // AIV:6 SetFlag on MTE2
        {
            set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
        }
        // AIV:7 SetFlag on MTE3
        {
            set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
        }
        const int32_t _stop_0 = rti_trips;
        const int32_t _step_0 = static_cast<int32_t>(1);
        for (int32_t rti = static_cast<int32_t>(0); (_step_0 > 0 ? rti < _stop_0 : rti > _stop_0); rti += _step_0) {
            if ((rti == static_cast<int32_t>(0))) {
                // AIV:8.0.yes.0 GM->UB/pad on MTE2
                {
                    copy_gm_to_ubuf_align_b32(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__gm__ float*>(WS + (static_cast<int64_t>((((static_cast<int64_t>(((static_cast<int32_t>(0) * WS_M) + (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + (rti * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16)))) * static_cast<int64_t>(WS_STRIDE)) + static_cast<int64_t>((floor_mod((block + (rti * static_cast<int32_t>(48))), r_ntiles) * static_cast<int32_t>(64)))) * static_cast<int32_t>(4))))), 0, static_cast<uint16_t>(static_cast<int64_t>(scalar_max(static_cast<int32_t>(1), scalar_min(static_cast<int32_t>(16), (M - (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + (rti * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16))))))), static_cast<uint32_t>(256), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(((static_cast<int64_t>(WS_STRIDE) - 64) * 4)), static_cast<uint32_t>(0));
                }
                // AIV:8.0.yes.1 GM->UB/pad on MTE2
                {
                    copy_gm_to_ubuf_align_b32(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + ((static_cast<int64_t>(static_cast<int32_t>(1)) * 1024)) * 32 / 8)), reinterpret_cast<__gm__ float*>(WS + (static_cast<int64_t>((((static_cast<int64_t>((WS_M + (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + (rti * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16)))) * static_cast<int64_t>(WS_STRIDE)) + static_cast<int64_t>((floor_mod((block + (rti * static_cast<int32_t>(48))), r_ntiles) * static_cast<int32_t>(64)))) * static_cast<int32_t>(4))))), 0, static_cast<uint16_t>(static_cast<int64_t>(scalar_max(static_cast<int32_t>(1), scalar_min(static_cast<int32_t>(16), (M - (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + (rti * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16))))))), static_cast<uint32_t>(256), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(((static_cast<int64_t>(WS_STRIDE) - 64) * 4)), static_cast<uint32_t>(0));
                }
                // AIV:8.0.yes.2 GM->UB/pad on MTE2
                {
                    copy_gm_to_ubuf_align_b32(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + ((static_cast<int64_t>(static_cast<int32_t>(2)) * 1024)) * 32 / 8)), reinterpret_cast<__gm__ float*>(WS + (static_cast<int64_t>((((static_cast<int64_t>(((static_cast<int32_t>(2) * WS_M) + (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + (rti * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16)))) * static_cast<int64_t>(WS_STRIDE)) + static_cast<int64_t>((floor_mod((block + (rti * static_cast<int32_t>(48))), r_ntiles) * static_cast<int32_t>(64)))) * static_cast<int32_t>(4))))), 0, static_cast<uint16_t>(static_cast<int64_t>(scalar_max(static_cast<int32_t>(1), scalar_min(static_cast<int32_t>(16), (M - (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + (rti * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16))))))), static_cast<uint32_t>(256), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(((static_cast<int64_t>(WS_STRIDE) - 64) * 4)), static_cast<uint32_t>(0));
                }
                // AIV:8.0.yes.3 GM->UB/pad on MTE2
                {
                    copy_gm_to_ubuf_align_b32(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + ((static_cast<int64_t>(static_cast<int32_t>(3)) * 1024)) * 32 / 8)), reinterpret_cast<__gm__ float*>(WS + (static_cast<int64_t>((((static_cast<int64_t>(((static_cast<int32_t>(3) * WS_M) + (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + (rti * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16)))) * static_cast<int64_t>(WS_STRIDE)) + static_cast<int64_t>((floor_mod((block + (rti * static_cast<int32_t>(48))), r_ntiles) * static_cast<int32_t>(64)))) * static_cast<int32_t>(4))))), 0, static_cast<uint16_t>(static_cast<int64_t>(scalar_max(static_cast<int32_t>(1), scalar_min(static_cast<int32_t>(16), (M - (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + (rti * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16))))))), static_cast<uint32_t>(256), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(((static_cast<int64_t>(WS_STRIDE) - 64) * 4)), static_cast<uint32_t>(0));
                }
                // AIV:8.0.yes.4 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_V, EVENT_ID1);
                }
                // AIV:8.0.yes.5 WaitFlag on V
                {
                    wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID1);
                }
            }
            // AIV:8.1 WaitFlag on V
            {
                wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
            }
            // AIV:8.2 SetFlag on V
            {
                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:8.3 WaitFlag on MTE2
            {
                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:8.4 WaitFlag on MTE2
            {
                wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:8.5 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
            }
            // AIV:8.6 WaitFlag on MTE3
            {
                wait_flag(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
            }
            if (((rti + static_cast<int32_t>(1)) < rti_trips)) {
                // AIV:8.7.yes.0 GM->UB/pad on MTE2
                {
                    copy_gm_to_ubuf_align_b32(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>((static_cast<int32_t>((rti & static_cast<int32_t>(1))) ^ static_cast<int32_t>(1)))) * 16384 + 0)), reinterpret_cast<__gm__ float*>(WS + (static_cast<int64_t>((((static_cast<int64_t>(((static_cast<int32_t>(0) * WS_M) + (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + ((rti + static_cast<int32_t>(1)) * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16)))) * static_cast<int64_t>(WS_STRIDE)) + static_cast<int64_t>((floor_mod((block + ((rti + static_cast<int32_t>(1)) * static_cast<int32_t>(48))), r_ntiles) * static_cast<int32_t>(64)))) * static_cast<int32_t>(4))))), 0, static_cast<uint16_t>(static_cast<int64_t>(scalar_max(static_cast<int32_t>(1), scalar_min(static_cast<int32_t>(16), (M - (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + ((rti + static_cast<int32_t>(1)) * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16))))))), static_cast<uint32_t>(256), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(((static_cast<int64_t>(WS_STRIDE) - 64) * 4)), static_cast<uint32_t>(0));
                }
                // AIV:8.7.yes.1 GM->UB/pad on MTE2
                {
                    copy_gm_to_ubuf_align_b32(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>((static_cast<int32_t>((rti & static_cast<int32_t>(1))) ^ static_cast<int32_t>(1)))) * 16384 + ((static_cast<int64_t>(static_cast<int32_t>(1)) * 1024)) * 32 / 8)), reinterpret_cast<__gm__ float*>(WS + (static_cast<int64_t>((((static_cast<int64_t>((WS_M + (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + ((rti + static_cast<int32_t>(1)) * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16)))) * static_cast<int64_t>(WS_STRIDE)) + static_cast<int64_t>((floor_mod((block + ((rti + static_cast<int32_t>(1)) * static_cast<int32_t>(48))), r_ntiles) * static_cast<int32_t>(64)))) * static_cast<int32_t>(4))))), 0, static_cast<uint16_t>(static_cast<int64_t>(scalar_max(static_cast<int32_t>(1), scalar_min(static_cast<int32_t>(16), (M - (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + ((rti + static_cast<int32_t>(1)) * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16))))))), static_cast<uint32_t>(256), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(((static_cast<int64_t>(WS_STRIDE) - 64) * 4)), static_cast<uint32_t>(0));
                }
                // AIV:8.7.yes.2 GM->UB/pad on MTE2
                {
                    copy_gm_to_ubuf_align_b32(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>((static_cast<int32_t>((rti & static_cast<int32_t>(1))) ^ static_cast<int32_t>(1)))) * 16384 + ((static_cast<int64_t>(static_cast<int32_t>(2)) * 1024)) * 32 / 8)), reinterpret_cast<__gm__ float*>(WS + (static_cast<int64_t>((((static_cast<int64_t>(((static_cast<int32_t>(2) * WS_M) + (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + ((rti + static_cast<int32_t>(1)) * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16)))) * static_cast<int64_t>(WS_STRIDE)) + static_cast<int64_t>((floor_mod((block + ((rti + static_cast<int32_t>(1)) * static_cast<int32_t>(48))), r_ntiles) * static_cast<int32_t>(64)))) * static_cast<int32_t>(4))))), 0, static_cast<uint16_t>(static_cast<int64_t>(scalar_max(static_cast<int32_t>(1), scalar_min(static_cast<int32_t>(16), (M - (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + ((rti + static_cast<int32_t>(1)) * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16))))))), static_cast<uint32_t>(256), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(((static_cast<int64_t>(WS_STRIDE) - 64) * 4)), static_cast<uint32_t>(0));
                }
                // AIV:8.7.yes.3 GM->UB/pad on MTE2
                {
                    copy_gm_to_ubuf_align_b32(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>((static_cast<int32_t>((rti & static_cast<int32_t>(1))) ^ static_cast<int32_t>(1)))) * 16384 + ((static_cast<int64_t>(static_cast<int32_t>(3)) * 1024)) * 32 / 8)), reinterpret_cast<__gm__ float*>(WS + (static_cast<int64_t>((((static_cast<int64_t>(((static_cast<int32_t>(3) * WS_M) + (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + ((rti + static_cast<int32_t>(1)) * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16)))) * static_cast<int64_t>(WS_STRIDE)) + static_cast<int64_t>((floor_mod((block + ((rti + static_cast<int32_t>(1)) * static_cast<int32_t>(48))), r_ntiles) * static_cast<int32_t>(64)))) * static_cast<int32_t>(4))))), 0, static_cast<uint16_t>(static_cast<int64_t>(scalar_max(static_cast<int32_t>(1), scalar_min(static_cast<int32_t>(16), (M - (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + ((rti + static_cast<int32_t>(1)) * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16))))))), static_cast<uint32_t>(256), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(((static_cast<int64_t>(WS_STRIDE) - 64) * 4)), static_cast<uint32_t>(0));
                }
            }
            // AIV:8.8 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
            }
            // AIV:8.9 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>((rti & static_cast<int32_t>(1)))) * 16384 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>((rti & static_cast<int32_t>(1)))) * 16384 + ((static_cast<int64_t>(static_cast<int32_t>(1)) * 1024)) * 32 / 8));
                set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                vadd(_dst + (0), _s0 + (0), _s1 + (0), 16, 1, 1, 1, 8, 8, 8);
            }
            // AIV:8.10 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:8.11 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>((rti & static_cast<int32_t>(1)))) * 16384 + ((static_cast<int64_t>(static_cast<int32_t>(2)) * 1024)) * 32 / 8));
                vadd(_dst + (0), _s0 + (0), _s1 + (0), 16, 1, 1, 1, 8, 8, 8);
            }
            // AIV:8.12 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:8.13 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>((rti & static_cast<int32_t>(1)))) * 16384 + ((static_cast<int64_t>(static_cast<int32_t>(3)) * 1024)) * 32 / 8));
                vadd(_dst + (0), _s0 + (0), _s1 + (0), 16, 1, 1, 1, 8, 8, 8);
            }
            // AIV:8.14 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:8.15 Vector/cast on V
            {
                __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(32768 + static_cast<int64_t>(static_cast<int32_t>((rti & static_cast<int32_t>(1)))) * 2048 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                vconv_f322bf16r(_dst + (0), _src + (0), 16, 1, 1, 4, 8);
            }
            // AIV:8.16 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            if (((floor_mod((block + (rti * static_cast<int32_t>(48))), r_ntiles) * static_cast<int32_t>(64)) < RANK)) {
                // AIV:8.17.yes.0 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(69632 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(32768 + static_cast<int64_t>(static_cast<int32_t>((rti & static_cast<int32_t>(1)))) * 2048 + 0));
                    vconv_bf162f32(_dst + (0), _src + (0), 16, 1, 1, 8, 4);
                }
                // AIV:8.17.yes.1 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:8.17.yes.2 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(73728 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(69632 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    vmuls(_dst + (0), _src + (0), static_cast<float>(inv_hc), 16, 1, 1, 8, 8);
                }
                // AIV:8.17.yes.3 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:8.17.yes.4 Vector/neg on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(73728 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    vmuls(_dst + (0), _src + (0), static_cast<float>(-1.0f), 16, 1, 1, 8, 8);
                }
                // AIV:8.17.yes.5 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:8.17.yes.6 Vector/exp on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    vexp(_dst + (0), _src + (0), 16, 1, 1, 8, 8);
                }
                // AIV:8.17.yes.7 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:8.17.yes.8 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 16, 1, 1, 8, 8);
                }
                // AIV:8.17.yes.9 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:8.17.yes.10 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(135168 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(73728 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 16, 1, 1, 1, 8, 8, 8);
                }
                // AIV:8.17.yes.11 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:8.17.yes.12 Vector/cast on V
                {
                    __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(32768 + static_cast<int64_t>(static_cast<int32_t>((rti & static_cast<int32_t>(1)))) * 2048 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(135168 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    vconv_f322bf16r(_dst + (0), _src + (0), 16, 1, 1, 4, 8);
                }
            }
            if ((static_cast<int32_t>((rti & static_cast<int32_t>(1))) == static_cast<int32_t>(0))) {
                // AIV:8.18.yes.0 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                }
                // AIV:8.18.yes.1 WaitFlag on MTE3
                {
                    wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                }
            } else {
                // AIV:8.18.no.0 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE3, EVENT_ID1);
                }
                // AIV:8.18.no.1 WaitFlag on MTE3
                {
                    wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID1);
                }
            }
            // AIV:8.19 UB->GM/pad on MTE3
            {
                copy_ubuf_to_gm_align_b16(reinterpret_cast<__gm__ bfloat16_t*>(O + (static_cast<int64_t>((((static_cast<int64_t>((scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + (rti * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16))) * static_cast<int64_t>(N)) + static_cast<int64_t>((floor_mod((block + (rti * static_cast<int32_t>(48))), r_ntiles) * static_cast<int32_t>(64)))) * static_cast<int32_t>(2))))), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(32768 + static_cast<int64_t>(static_cast<int32_t>((rti & static_cast<int32_t>(1)))) * 2048 + 0)), 0, static_cast<uint16_t>(static_cast<int64_t>(scalar_max(static_cast<int32_t>(1), scalar_min(static_cast<int32_t>(16), (M - (scalar_min((r_mtiles - static_cast<int32_t>(1)), floor_div((block + (rti * static_cast<int32_t>(48))), r_ntiles)) * static_cast<int32_t>(16))))))), static_cast<uint32_t>((static_cast<int64_t>(scalar_max(static_cast<int32_t>(1), scalar_min(static_cast<int32_t>(64), (WIDTH - (floor_mod((block + (rti * static_cast<int32_t>(48))), r_ntiles) * static_cast<int32_t>(64)))))) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>((4 - ((static_cast<int64_t>(scalar_max(static_cast<int32_t>(1), scalar_min(static_cast<int32_t>(64), (WIDTH - (floor_mod((block + (rti * static_cast<int32_t>(48))), r_ntiles) * static_cast<int32_t>(64)))))) * 2) + 31) / 32)), static_cast<uint32_t>(((static_cast<int64_t>(N) - static_cast<int64_t>(scalar_max(static_cast<int32_t>(1), scalar_min(static_cast<int32_t>(64), (WIDTH - (floor_mod((block + (rti * static_cast<int32_t>(48))), r_ntiles) * static_cast<int32_t>(64))))))) * 2)));
            }
            // AIV:8.20 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
            }
        }
        // AIV:9 WaitFlag on V
        {
            wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
        }
        // AIV:10 SetFlag on V
        {
            set_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
        }
        // AIV:11 WaitFlag on MTE2
        {
            wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
        }
        // AIV:12 WaitFlag on MTE2
        {
            wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
        }
        // AIV:13 SetFlag on MTE2
        {
            set_flag(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
        }
        // AIV:14 WaitFlag on MTE3
        {
            wait_flag(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
        }
        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
    }
}

extern "C" bool check_hc_down_silu_aiv_reduce_sk4_r16_c64_scalars(int32_t M, int32_t WS_M, int32_t N, int32_t RANK, int32_t WIDTH, int32_t WS_STRIDE, int32_t HC) {
    return M >= static_cast<int32_t>(1) && M <= static_cast<int32_t>(8192) && WS_M >= static_cast<int32_t>(16) && WS_M <= static_cast<int32_t>(8192) && N >= static_cast<int32_t>(64) && N <= static_cast<int32_t>(8192) && RANK >= static_cast<int32_t>(64) && RANK <= static_cast<int32_t>(8192) && (RANK % static_cast<int32_t>(64) == 0) && WIDTH >= static_cast<int32_t>(1) && WIDTH <= static_cast<int32_t>(8192) && WS_STRIDE >= static_cast<int32_t>(64) && WS_STRIDE <= static_cast<int32_t>(8192) && (WS_STRIDE % static_cast<int32_t>(16) == 0) && HC >= static_cast<int32_t>(1) && HC <= static_cast<int32_t>(65536);
}

extern "C" void launch_hc_down_silu_aiv_reduce_sk4_r16_c64(int32_t M, int32_t WS_M, int32_t N, int32_t RANK, int32_t WIDTH, int32_t WS_STRIDE, int32_t HC, void* WS, void* O, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return;
    if (!check_hc_down_silu_aiv_reduce_sk4_r16_c64_scalars(M, WS_M, N, RANK, WIDTH, WS_STRIDE, HC)) return;
    hc_down_silu_aiv_reduce_sk4_r16_c64<<<block_dim, nullptr, stream>>>(M, WS_M, N, RANK, WIDTH, WS_STRIDE, HC, static_cast<uint8_t*>(WS), static_cast<uint8_t*>(O));
}

extern "C" bool check_launch_hc_down_silu_aiv_reduce_sk4_r16_c64(int32_t M, int32_t WS_M, int32_t N, int32_t RANK, int32_t WIDTH, int32_t WS_STRIDE, int32_t HC, void* WS, uint64_t WS_bytes, void* O, uint64_t O_bytes, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return false;
    if (!check_hc_down_silu_aiv_reduce_sk4_r16_c64_scalars(M, WS_M, N, RANK, WIDTH, WS_STRIDE, HC)) return false;
    uint64_t _req_WS = 1073741824ULL;
    uintptr_t _ptr_WS = reinterpret_cast<uintptr_t>(WS);
    if (!_ptr_WS || _ptr_WS % 32 || WS_bytes < _req_WS || _req_WS > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_WS < WS_bytes) return false;
    uint64_t _req_O = 2147483648ULL;
    uintptr_t _ptr_O = reinterpret_cast<uintptr_t>(O);
    if (!_ptr_O || _ptr_O % 32 || O_bytes < _req_O || _req_O > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_O < O_bytes) return false;
    if (_ptr_WS <= _ptr_O ? _ptr_O - _ptr_WS < _req_WS : _ptr_WS - _ptr_O < _req_O) return false;
    return true;
}
extern "C" bool launch_checked_hc_down_silu_aiv_reduce_sk4_r16_c64(int32_t M, int32_t WS_M, int32_t N, int32_t RANK, int32_t WIDTH, int32_t WS_STRIDE, int32_t HC, void* WS, uint64_t WS_bytes, void* O, uint64_t O_bytes, uint32_t block_dim, void* stream) {
    if (!check_launch_hc_down_silu_aiv_reduce_sk4_r16_c64(M, WS_M, N, RANK, WIDTH, WS_STRIDE, HC, WS, WS_bytes, O, O_bytes, block_dim, stream)) return false;
    hc_down_silu_aiv_reduce_sk4_r16_c64<<<block_dim, nullptr, stream>>>(M, WS_M, N, RANK, WIDTH, WS_STRIDE, HC, static_cast<uint8_t*>(WS), static_cast<uint8_t*>(O));
    return true;
}
