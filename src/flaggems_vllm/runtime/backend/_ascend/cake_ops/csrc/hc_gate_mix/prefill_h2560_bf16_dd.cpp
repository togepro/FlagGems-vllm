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
// Auto-generated standalone Ascend 910C Bare-CCE kernel for hc_gate_mix (prefill_h2560_bf16_dd).
// Target: dav-2201-bare (--cce-aicore-arch=dav-c220-vec), block_dim=48.
// Provenance: FlagEvoCompiler CakeIR commit 7b6dd187.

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

extern "C" __global__ __vector__ __aicore__ void hc_gate_mix_prefill_bf16_h2560_dd(int32_t N, GM_ADDR x, GM_ADDR gate, GM_ADDR y) {
    using namespace AscendC;
    KERNEL_TASK_TYPE_DEFAULT(KERNEL_TYPE_AIV_ONLY);
#if defined(__CCE_AICORE__) && !defined(__DAV_C220_VEC__) && !(defined(__CCE_AICORE_ENABLE_MIX__) && __CCE_AICORE__ == 220)
#error "Pure-AIV dav-2201-bare kernel 'hc_gate_mix_prefill_bf16_h2560_dd' requires --cce-aicore-arch=dav-c220-vec (or --npu-arch=dav-2201)"
#endif
    if ASCEND_IS_AIV {
        set_mask_norm();
        const uintptr_t _cake_l2_off_disable = reinterpret_cast<uintptr_t>(AscendC::L2CacheAlter<uint8_t, AscendC::CacheRwMode::RW>(reinterpret_cast<__gm__ uint8_t*>(static_cast<uintptr_t>(0)), AscendC::CacheMode::CACHE_MODE_DISABLE));
        const int32_t block = GetBlockIdx();
        const int32_t sub = 0;
        const int32_t group = block;
        const int32_t rank = 0;
        // AIV:0 Bind on S
        int32_t pp_i_m = scalar_max(static_cast<int32_t>(0), floor_div(((N - block) + static_cast<int32_t>(47)), static_cast<int32_t>(48)));
        // AIV:1 Bind on S
        int32_t pp_i_pairs = floor_div(pp_i_m, static_cast<int32_t>(2));
        // AIV:2 Bind on S
        int32_t pp_i_pstop = (block + (pp_i_pairs * static_cast<int32_t>(96)));
        if ((pp_i_pairs >= static_cast<int32_t>(1))) {
            // AIV:3.yes.0 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:3.yes.1 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID1);
            }
            // AIV:3.yes.2 WaitFlag on MTE2
            {
                wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:3.yes.3 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(x + (((static_cast<int64_t>(block) * 10240)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 640, 0, 0);
            }
            // AIV:3.yes.4 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(gate + (((static_cast<int64_t>(block) * 10240)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 640, 0, 0);
            }
            // AIV:3.yes.5 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
            }
            // AIV:3.yes.6 WaitFlag on MTE2
            {
                wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID1);
            }
            // AIV:3.yes.7 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 20480 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(x + (((static_cast<int64_t>((block + static_cast<int32_t>(48))) * 10240)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 640, 0, 0);
            }
            // AIV:3.yes.8 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(1)) * 20480 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(gate + (((static_cast<int64_t>((block + static_cast<int32_t>(48))) * 10240)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 640, 0, 0);
            }
            // AIV:3.yes.9 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_V, EVENT_ID1);
            }
            // AIV:3.yes.10 WaitFlag on V
            {
                wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
            }
            // AIV:3.yes.11 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
            }
            // AIV:3.yes.12 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
            }
            // AIV:3.yes.13 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.14 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vmuls(_dst + (0), _src + (0), static_cast<float>(-1.0f), 80, 1, 1, 8, 8);
            }
            // AIV:3.yes.15 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.16 Vector/exp on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vexp(_dst + (0), _src + (0), 80, 1, 1, 8, 8);
            }
            // AIV:3.yes.17 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.18 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 80, 1, 1, 8, 8);
            }
            // AIV:3.yes.19 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.20 Vector/div on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vdiv(_dst + (0), _s0 + (0), _s1 + (0), 80, 1, 1, 1, 8, 8, 8);
            }
            // AIV:3.yes.21 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.22 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(2560)) * 1)) * 32 / 8));
                vadd(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
            }
            // AIV:3.yes.23 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(5120)) * 1)) * 16 / 8));
                vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
            }
            // AIV:3.yes.24 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.25 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(5120)) * 1)) * 16 / 8));
                vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
            }
            // AIV:3.yes.26 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.27 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vmuls(_dst + (0), _src + (0), static_cast<float>(-1.0f), 80, 1, 1, 8, 8);
            }
            // AIV:3.yes.28 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.29 Vector/exp on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vexp(_dst + (0), _src + (0), 80, 1, 1, 8, 8);
            }
            // AIV:3.yes.30 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.31 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 80, 1, 1, 8, 8);
            }
            // AIV:3.yes.32 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.33 Vector/div on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vdiv(_dst + (0), _s0 + (0), _s1 + (0), 80, 1, 1, 1, 8, 8, 8);
            }
            // AIV:3.yes.34 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.35 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vadd(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
            }
            // AIV:3.yes.36 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.37 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(2560)) * 1)) * 32 / 8));
                vadd(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
            }
            // AIV:3.yes.38 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.39 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vmuls(_dst + (0), _src + (0), static_cast<float>(0.25f), 40, 1, 1, 8, 8);
            }
            // AIV:3.yes.40 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.41 Vector/cast on V
            {
                __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vconv_f322bf16r(_dst + (0), _src + (0), 40, 1, 1, 4, 8);
            }
            // AIV:3.yes.42 SetFlag on V
            {
                set_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
            }
            const int32_t _stop_0 = pp_i_pairs;
            const int32_t _step_0 = static_cast<int32_t>(1);
            for (int32_t pp_i = static_cast<int32_t>(1); (_step_0 > 0 ? pp_i < _stop_0 : pp_i > _stop_0); pp_i += _step_0) {
                // AIV:3.yes.43.0 WaitFlag on MTE3
                {
                    wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                }
                // AIV:3.yes.43.1 UB->GM/plain on MTE3
                {
                    copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(y + (((static_cast<int64_t>((block + ((pp_i - static_cast<int32_t>(1)) * static_cast<int32_t>(96)))) * 2560)) * 16 / 8))) + _cake_l2_off_disable), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), 0, 1, 160, 0, 0);
                }
                // AIV:3.yes.43.2 SetFlag on MTE3
                {
                    set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
                }
                // AIV:3.yes.43.3 WaitFlag on V
                {
                    wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID1);
                }
                // AIV:3.yes.43.4 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 20480 + 0));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
                }
                // AIV:3.yes.43.5 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(1)) * 20480 + 0));
                    vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
                }
                // AIV:3.yes.43.6 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.7 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vmuls(_dst + (0), _src + (0), static_cast<float>(-1.0f), 80, 1, 1, 8, 8);
                }
                // AIV:3.yes.43.8 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.9 Vector/exp on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vexp(_dst + (0), _src + (0), 80, 1, 1, 8, 8);
                }
                // AIV:3.yes.43.10 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.11 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 80, 1, 1, 8, 8);
                }
                // AIV:3.yes.43.12 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.13 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 80, 1, 1, 1, 8, 8, 8);
                }
                // AIV:3.yes.43.14 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.15 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(2560)) * 1)) * 32 / 8));
                    vadd(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:3.yes.43.16 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(5120)) * 1)) * 16 / 8));
                    vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
                }
                // AIV:3.yes.43.17 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.18 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(1)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(5120)) * 1)) * 16 / 8));
                    vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
                }
                // AIV:3.yes.43.19 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.20 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vmuls(_dst + (0), _src + (0), static_cast<float>(-1.0f), 80, 1, 1, 8, 8);
                }
                // AIV:3.yes.43.21 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.22 Vector/exp on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vexp(_dst + (0), _src + (0), 80, 1, 1, 8, 8);
                }
                // AIV:3.yes.43.23 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.24 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 80, 1, 1, 8, 8);
                }
                // AIV:3.yes.43.25 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.26 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 80, 1, 1, 1, 8, 8, 8);
                }
                // AIV:3.yes.43.27 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.28 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vadd(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:3.yes.43.29 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.30 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(2560)) * 1)) * 32 / 8));
                    vadd(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:3.yes.43.31 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.32 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmuls(_dst + (0), _src + (0), static_cast<float>(0.25f), 40, 1, 1, 8, 8);
                }
                // AIV:3.yes.43.33 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.34 Vector/cast on V
                {
                    __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vconv_f322bf16r(_dst + (0), _src + (0), 40, 1, 1, 4, 8);
                }
                // AIV:3.yes.43.35 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE3, EVENT_ID1);
                }
                // AIV:3.yes.43.36 WaitFlag on MTE2
                {
                    wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
                }
                // AIV:3.yes.43.37 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(x + (((static_cast<int64_t>((block + (pp_i * static_cast<int32_t>(96)))) * 10240)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 640, 0, 0);
                }
                // AIV:3.yes.43.38 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(gate + (((static_cast<int64_t>((block + (pp_i * static_cast<int32_t>(96)))) * 10240)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 640, 0, 0);
                }
                // AIV:3.yes.43.39 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:3.yes.43.40 WaitFlag on MTE3
                {
                    wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID1);
                }
                // AIV:3.yes.43.41 UB->GM/plain on MTE3
                {
                    copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(y + (((static_cast<int64_t>(((block + ((pp_i - static_cast<int32_t>(1)) * static_cast<int32_t>(96))) + static_cast<int32_t>(48))) * 2560)) * 16 / 8))) + _cake_l2_off_disable), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), 0, 1, 160, 0, 0);
                }
                // AIV:3.yes.43.42 SetFlag on MTE3
                {
                    set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID1);
                }
                // AIV:3.yes.43.43 WaitFlag on V
                {
                    wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:3.yes.43.44 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
                }
                // AIV:3.yes.43.45 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
                }
                // AIV:3.yes.43.46 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.47 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vmuls(_dst + (0), _src + (0), static_cast<float>(-1.0f), 80, 1, 1, 8, 8);
                }
                // AIV:3.yes.43.48 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.49 Vector/exp on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vexp(_dst + (0), _src + (0), 80, 1, 1, 8, 8);
                }
                // AIV:3.yes.43.50 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.51 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 80, 1, 1, 8, 8);
                }
                // AIV:3.yes.43.52 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.53 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 80, 1, 1, 1, 8, 8, 8);
                }
                // AIV:3.yes.43.54 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.55 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(2560)) * 1)) * 32 / 8));
                    vadd(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:3.yes.43.56 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(5120)) * 1)) * 16 / 8));
                    vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
                }
                // AIV:3.yes.43.57 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.58 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(5120)) * 1)) * 16 / 8));
                    vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
                }
                // AIV:3.yes.43.59 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.60 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vmuls(_dst + (0), _src + (0), static_cast<float>(-1.0f), 80, 1, 1, 8, 8);
                }
                // AIV:3.yes.43.61 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.62 Vector/exp on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vexp(_dst + (0), _src + (0), 80, 1, 1, 8, 8);
                }
                // AIV:3.yes.43.63 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.64 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 80, 1, 1, 8, 8);
                }
                // AIV:3.yes.43.65 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.66 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 80, 1, 1, 1, 8, 8, 8);
                }
                // AIV:3.yes.43.67 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.68 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vadd(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:3.yes.43.69 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.70 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(2560)) * 1)) * 32 / 8));
                    vadd(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:3.yes.43.71 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.72 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmuls(_dst + (0), _src + (0), static_cast<float>(0.25f), 40, 1, 1, 8, 8);
                }
                // AIV:3.yes.43.73 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:3.yes.43.74 Vector/cast on V
                {
                    __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                    vconv_f322bf16r(_dst + (0), _src + (0), 40, 1, 1, 4, 8);
                }
                // AIV:3.yes.43.75 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                }
                // AIV:3.yes.43.76 WaitFlag on MTE2
                {
                    wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID1);
                }
                // AIV:3.yes.43.77 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 20480 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(x + (((static_cast<int64_t>(((block + (pp_i * static_cast<int32_t>(96))) + static_cast<int32_t>(48))) * 10240)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 640, 0, 0);
                }
                // AIV:3.yes.43.78 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(1)) * 20480 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(gate + (((static_cast<int64_t>(((block + (pp_i * static_cast<int32_t>(96))) + static_cast<int32_t>(48))) * 10240)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 640, 0, 0);
                }
                // AIV:3.yes.43.79 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_V, EVENT_ID1);
                }
            }
            // AIV:3.yes.44 WaitFlag on MTE3
            {
                wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
            }
            // AIV:3.yes.45 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(y + (((static_cast<int64_t>((block + ((pp_i_pairs - static_cast<int32_t>(1)) * static_cast<int32_t>(96)))) * 2560)) * 16 / 8))) + _cake_l2_off_disable), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), 0, 1, 160, 0, 0);
            }
            // AIV:3.yes.46 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:3.yes.47 WaitFlag on V
            {
                wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID1);
            }
            // AIV:3.yes.48 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 20480 + 0));
                set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
            }
            // AIV:3.yes.49 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(1)) * 20480 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
            }
            // AIV:3.yes.50 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.51 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vmuls(_dst + (0), _src + (0), static_cast<float>(-1.0f), 80, 1, 1, 8, 8);
            }
            // AIV:3.yes.52 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.53 Vector/exp on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vexp(_dst + (0), _src + (0), 80, 1, 1, 8, 8);
            }
            // AIV:3.yes.54 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.55 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 80, 1, 1, 8, 8);
            }
            // AIV:3.yes.56 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.57 Vector/div on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vdiv(_dst + (0), _s0 + (0), _s1 + (0), 80, 1, 1, 1, 8, 8, 8);
            }
            // AIV:3.yes.58 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.59 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(2560)) * 1)) * 32 / 8));
                vadd(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
            }
            // AIV:3.yes.60 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(5120)) * 1)) * 16 / 8));
                vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
            }
            // AIV:3.yes.61 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.62 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(1)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(5120)) * 1)) * 16 / 8));
                vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
            }
            // AIV:3.yes.63 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.64 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vmuls(_dst + (0), _src + (0), static_cast<float>(-1.0f), 80, 1, 1, 8, 8);
            }
            // AIV:3.yes.65 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.66 Vector/exp on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vexp(_dst + (0), _src + (0), 80, 1, 1, 8, 8);
            }
            // AIV:3.yes.67 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.68 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 80, 1, 1, 8, 8);
            }
            // AIV:3.yes.69 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.70 Vector/div on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vdiv(_dst + (0), _s0 + (0), _s1 + (0), 80, 1, 1, 1, 8, 8, 8);
            }
            // AIV:3.yes.71 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.72 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vadd(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
            }
            // AIV:3.yes.73 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.74 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(2560)) * 1)) * 32 / 8));
                vadd(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
            }
            // AIV:3.yes.75 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.76 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vmuls(_dst + (0), _src + (0), static_cast<float>(0.25f), 40, 1, 1, 8, 8);
            }
            // AIV:3.yes.77 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:3.yes.78 Vector/cast on V
            {
                __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vconv_f322bf16r(_dst + (0), _src + (0), 40, 1, 1, 4, 8);
            }
            // AIV:3.yes.79 SetFlag on V
            {
                set_flag(PIPE_V, PIPE_MTE3, EVENT_ID1);
            }
            // AIV:3.yes.80 WaitFlag on MTE3
            {
                wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID1);
            }
            // AIV:3.yes.81 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(y + (((static_cast<int64_t>(((block + ((pp_i_pairs - static_cast<int32_t>(1)) * static_cast<int32_t>(96))) + static_cast<int32_t>(48))) * 2560)) * 16 / 8))) + _cake_l2_off_disable), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), 0, 1, 160, 0, 0);
            }
            // AIV:3.yes.82 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID1);
            }
            // AIV:3.yes.83 WaitFlag on MTE2
            {
                wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:3.yes.84 WaitFlag on MTE2
            {
                wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID1);
            }
        }
        const int32_t _stop_1 = N;
        const int32_t _step_1 = static_cast<int32_t>(48);
        for (int32_t pp_i_tail = pp_i_pstop; (_step_1 > 0 ? pp_i_tail < _stop_1 : pp_i_tail > _stop_1); pp_i_tail += _step_1) {
            // AIV:4.0 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(x + (((static_cast<int64_t>(pp_i_tail) * 10240)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 640, 0, 0);
            }
            // AIV:4.1 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(gate + (((static_cast<int64_t>(pp_i_tail) * 10240)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 640, 0, 0);
            }
            // AIV:4.2 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
            }
            // AIV:4.3 WaitFlag on V
            {
                wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
            }
            // AIV:4.4 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
            }
            // AIV:4.5 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
            }
            // AIV:4.6 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:4.7 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vmuls(_dst + (0), _src + (0), static_cast<float>(-1.0f), 80, 1, 1, 8, 8);
            }
            // AIV:4.8 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:4.9 Vector/exp on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vexp(_dst + (0), _src + (0), 80, 1, 1, 8, 8);
            }
            // AIV:4.10 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:4.11 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 80, 1, 1, 8, 8);
            }
            // AIV:4.12 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:4.13 Vector/div on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vdiv(_dst + (0), _s0 + (0), _s1 + (0), 80, 1, 1, 1, 8, 8, 8);
            }
            // AIV:4.14 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:4.15 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(2560)) * 1)) * 32 / 8));
                vadd(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
            }
            // AIV:4.16 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(5120)) * 1)) * 16 / 8));
                vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
            }
            // AIV:4.17 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:4.18 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(5120)) * 1)) * 16 / 8));
                vconv_bf162f32(_dst + (0), _src + (0), 80, 1, 1, 8, 4);
            }
            // AIV:4.19 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:4.20 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vmuls(_dst + (0), _src + (0), static_cast<float>(-1.0f), 80, 1, 1, 8, 8);
            }
            // AIV:4.21 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:4.22 Vector/exp on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vexp(_dst + (0), _src + (0), 80, 1, 1, 8, 8);
            }
            // AIV:4.23 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:4.24 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 80, 1, 1, 8, 8);
            }
            // AIV:4.25 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:4.26 Vector/div on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(151808 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vdiv(_dst + (0), _s0 + (0), _s1 + (0), 80, 1, 1, 1, 8, 8, 8);
            }
            // AIV:4.27 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:4.28 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vadd(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
            }
            // AIV:4.29 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:4.30 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + ((static_cast<int64_t>(static_cast<int32_t>(2560)) * 1)) * 32 / 8));
                vadd(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
            }
            // AIV:4.31 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:4.32 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vmuls(_dst + (0), _src + (0), static_cast<float>(0.25f), 40, 1, 1, 8, 8);
            }
            // AIV:4.33 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:4.34 Vector/cast on V
            {
                __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(106496 + static_cast<int64_t>(static_cast<int32_t>(0)) * 20480 + 0));
                vconv_f322bf16r(_dst + (0), _src + (0), 40, 1, 1, 4, 8);
            }
            // AIV:4.35 SetFlag on V
            {
                set_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
            }
            // AIV:4.36 WaitFlag on MTE3
            {
                wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
            }
            // AIV:4.37 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(y + (((static_cast<int64_t>(pp_i_tail) * 2560)) * 16 / 8))) + _cake_l2_off_disable), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), 0, 1, 160, 0, 0);
            }
            // AIV:4.38 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:4.39 WaitFlag on MTE2
            {
                wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
            }
        }
        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
    }
}

extern "C" bool check_hc_gate_mix_prefill_bf16_h2560_dd_scalars(int32_t N) {
    return N >= static_cast<int32_t>(1) && N <= static_cast<int32_t>(65536);
}

extern "C" void launch_hc_gate_mix_prefill_bf16_h2560_dd(int32_t N, void* x, void* gate, void* y, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return;
    if (!check_hc_gate_mix_prefill_bf16_h2560_dd_scalars(N)) return;
    hc_gate_mix_prefill_bf16_h2560_dd<<<block_dim, nullptr, stream>>>(N, static_cast<uint8_t*>(x), static_cast<uint8_t*>(gate), static_cast<uint8_t*>(y));
}

extern "C" bool check_launch_hc_gate_mix_prefill_bf16_h2560_dd(int32_t N, void* x, uint64_t x_bytes, void* gate, uint64_t gate_bytes, void* y, uint64_t y_bytes, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return false;
    if (!check_hc_gate_mix_prefill_bf16_h2560_dd_scalars(N)) return false;
    uint64_t _req_x = ((static_cast<uint64_t>(N) == 0 || static_cast<uint64_t>(static_cast<int32_t>(10240)) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(N) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(10240)) + (static_cast<uint64_t>(static_cast<int32_t>(10240)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_x = reinterpret_cast<uintptr_t>(x);
    if (!_ptr_x || _ptr_x % 32 || x_bytes < _req_x || _req_x > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_x < x_bytes) return false;
    uint64_t _req_gate = ((static_cast<uint64_t>(N) == 0 || static_cast<uint64_t>(static_cast<int32_t>(10240)) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(N) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(10240)) + (static_cast<uint64_t>(static_cast<int32_t>(10240)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_gate = reinterpret_cast<uintptr_t>(gate);
    if (!_ptr_gate || _ptr_gate % 32 || gate_bytes < _req_gate || _req_gate > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_gate < gate_bytes) return false;
    uint64_t _req_y = ((static_cast<uint64_t>(N) == 0 || static_cast<uint64_t>(static_cast<int32_t>(2560)) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(N) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(2560)) + (static_cast<uint64_t>(static_cast<int32_t>(2560)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_y = reinterpret_cast<uintptr_t>(y);
    if (!_ptr_y || _ptr_y % 32 || y_bytes < _req_y || _req_y > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_y < y_bytes) return false;
    if (_ptr_x <= _ptr_y ? _ptr_y - _ptr_x < _req_x : _ptr_x - _ptr_y < _req_y) return false;
    if (_ptr_gate <= _ptr_y ? _ptr_y - _ptr_gate < _req_gate : _ptr_gate - _ptr_y < _req_y) return false;
    return true;
}
extern "C" bool launch_checked_hc_gate_mix_prefill_bf16_h2560_dd(int32_t N, void* x, uint64_t x_bytes, void* gate, uint64_t gate_bytes, void* y, uint64_t y_bytes, uint32_t block_dim, void* stream) {
    if (!check_launch_hc_gate_mix_prefill_bf16_h2560_dd(N, x, x_bytes, gate, gate_bytes, y, y_bytes, block_dim, stream)) return false;
    hc_gate_mix_prefill_bf16_h2560_dd<<<block_dim, nullptr, stream>>>(N, static_cast<uint8_t*>(x), static_cast<uint8_t*>(gate), static_cast<uint8_t*>(y));
    return true;
}
