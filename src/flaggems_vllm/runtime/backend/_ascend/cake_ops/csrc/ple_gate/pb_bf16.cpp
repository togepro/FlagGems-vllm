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
// Auto-generated standalone Ascend 910C Bare-CCE kernel for ple_gate (pb_bf16).
// Target: dav-2201-bare (--cce-aicore-arch=dav-c220-vec), block_dim=48.
// Provenance: FlagEvoCompiler CakeIR commit b4ad1d83.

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

extern "C" __global__ __vector__ __aicore__ void ple_gate_pb_bf16_l2r_streaming_l2w_n(int32_t T, float eps, GM_ADDR key, GM_ADDR query, GM_ADDR value, GM_ADDR kw, GM_ADDR qw, GM_ADDR cw, GM_ADDR gated, GM_ADDR normalized) {
    using namespace AscendC;
    KERNEL_TASK_TYPE_DEFAULT(KERNEL_TYPE_AIV_ONLY);
#if defined(__CCE_AICORE__) && !defined(__DAV_C220_VEC__) && !(defined(__CCE_AICORE_ENABLE_MIX__) && __CCE_AICORE__ == 220)
#error "Pure-AIV dav-2201-bare kernel 'ple_gate_pb_bf16_l2r_streaming_l2w_n' requires --cce-aicore-arch=dav-c220-vec (or --npu-arch=dav-2201)"
#endif
    if ASCEND_IS_AIV {
        set_mask_norm();
        const uintptr_t _cake_l2_off_disable = reinterpret_cast<uintptr_t>(AscendC::L2CacheAlter<uint8_t, AscendC::CacheRwMode::READ>(reinterpret_cast<__gm__ uint8_t*>(static_cast<uintptr_t>(0)), AscendC::CacheMode::CACHE_MODE_DISABLE));
        const int32_t block = GetBlockIdx();
        const int32_t sub = 0;
        const int32_t group = block;
        const int32_t rank = 0;
        if ((floor_div(block, static_cast<int32_t>(4)) < T)) {
            // AIV:0.yes.0 Vector/fill on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1920))));
                set_vector_mask(0x0ULL, 0xFFULL);
                vector_dup(_dst + (0), static_cast<float>(1.0f), 1, 1, 1, 8, 8);
            }
            // AIV:0.yes.1 Vector/fill on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1792))));
                vector_dup(_dst + (0), static_cast<float>(0.0f), 1, 1, 1, 8, 8);
            }
            // AIV:0.yes.2 Vector/fill on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1824))));
                vector_dup(_dst + (0), static_cast<float>(0.0f), 1, 1, 1, 8, 8);
            }
            // AIV:0.yes.3 Vector/fill on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1856))));
                vector_dup(_dst + (0), static_cast<float>(0.0f), 1, 1, 1, 8, 8);
            }
            // AIV:0.yes.4 Vector/fill on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1888))));
                vector_dup(_dst + (0), static_cast<float>(0.0f), 1, 1, 1, 8, 8);
            }
            // AIV:0.yes.5 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(kw + (((static_cast<int64_t>(floor_mod(block, static_cast<int32_t>(4))) * 2560)) * 16 / 8)), 0, 1, 160, 0, 0);
            }
            // AIV:0.yes.6 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(20480 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(qw + (((static_cast<int64_t>(floor_mod(block, static_cast<int32_t>(4))) * 2560)) * 16 / 8)), 0, 1, 160, 0, 0);
            }
            // AIV:0.yes.7 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(30720 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(cw + (((static_cast<int64_t>(floor_mod(block, static_cast<int32_t>(4))) * 2560)) * 16 / 8)), 0, 1, 160, 0, 0);
            }
            // AIV:0.yes.8 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_V, EVENT_ID4);
            }
            // AIV:0.yes.9 WaitFlag on V
            {
                wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID4);
            }
            // AIV:0.yes.10 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
            }
            // AIV:0.yes.11 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(20480 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
            }
            // AIV:0.yes.12 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(141568 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(30720 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
            }
            // AIV:0.yes.13 SetFlag on V
            {
                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID4);
            }
            // AIV:0.yes.14 WaitFlag on MTE2
            {
                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID4);
            }
            // AIV:0.yes.15 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.yes.16 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 40, 1, 1, 8, 8);
            }
            // AIV:0.yes.17 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 40, 1, 1, 8, 8);
            }
            // AIV:0.yes.18 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(141568 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 40, 1, 1, 8, 8);
            }
            // AIV:0.yes.19 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.yes.20 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
            }
            // AIV:0.yes.21 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.yes.22 SetFlag on V
            {
                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:0.yes.23 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
            }
            const int32_t _stop_0 = T;
            const int32_t _step_0 = static_cast<int32_t>(12);
            for (int32_t t = floor_div(block, static_cast<int32_t>(4)); (_step_0 > 0 ? t < _stop_0 : t > _stop_0); t += _step_0) {
                // AIV:0.yes.24.0 WaitFlag on MTE2
                {
                    wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
                }
                // AIV:0.yes.24.1 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(key + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(floor_mod(block, static_cast<int32_t>(4))) * 2560)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.24.2 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(20480 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(query + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(floor_mod(block, static_cast<int32_t>(4))) * 2560)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.24.3 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(30720 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(value + (((static_cast<int64_t>(t) * 2560)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.24.4 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:0.yes.24.5 WaitFlag on V
                {
                    wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:0.yes.24.6 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
                }
                // AIV:0.yes.24.7 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(20480 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                    vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
                }
                // AIV:0.yes.24.8 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(30720 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                    vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
                }
                // AIV:0.yes.24.9 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
                }
                // AIV:0.yes.24.10 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.11 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(141568 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.24.12 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.13 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.24.14 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.24.15 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(141568 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(141568 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.24.16 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.17 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.24.18 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + static_cast<int64_t>(static_cast<int32_t>(1280))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.24.19 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(141568 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + static_cast<int64_t>(static_cast<int32_t>(2560))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.24.20 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.21 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(141568 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.24.22 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1024))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 5, 1, 1, 8);
                }
                // AIV:0.yes.24.23 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + static_cast<int64_t>(static_cast<int32_t>(1280))));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1216))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 5, 1, 1, 8);
                }
                // AIV:0.yes.24.24 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + static_cast<int64_t>(static_cast<int32_t>(2560))));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1408))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 5, 1, 1, 8);
                }
                // AIV:0.yes.24.25 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.26 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(141568 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + static_cast<int64_t>(static_cast<int32_t>(3840))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.24.27 Reduce/sum on V
                {
                    auto _in = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1024))));
                    auto _out = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1792))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFULL);
                    vcadd(_out + 0, _in + 0, 1, 1, 1, 8, 0);
                }
                // AIV:0.yes.24.28 Reduce/sum on V
                {
                    auto _in = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1216))));
                    auto _out = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1824))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFULL);
                    vcadd(_out + 0, _in + 0, 1, 1, 1, 8, 0);
                }
                // AIV:0.yes.24.29 Reduce/sum on V
                {
                    auto _in = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1408))));
                    auto _out = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1856))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFULL);
                    vcadd(_out + 0, _in + 0, 1, 1, 1, 8, 0);
                }
                // AIV:0.yes.24.30 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.31 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + static_cast<int64_t>(static_cast<int32_t>(3840))));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1600))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 5, 1, 1, 8);
                }
                // AIV:0.yes.24.32 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1792))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1792))));
                    set_vector_mask(0x0ULL, 0xFFULL);
                    vmuls(_dst + (0), _src + (0), static_cast<float>(0.000390625f), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.33 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1824))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1824))));
                    vmuls(_dst + (0), _src + (0), static_cast<float>(0.000390625f), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.34 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1856))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1856))));
                    vmuls(_dst + (0), _src + (0), static_cast<float>(-0.01976423537605237f), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.35 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.36 Reduce/sum on V
                {
                    auto _in = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1600))));
                    auto _out = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1888))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFULL);
                    vcadd(_out + 0, _in + 0, 1, 1, 1, 8, 0);
                }
                // AIV:0.yes.24.37 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1792))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1792))));
                    set_vector_mask(0x0ULL, 0xFFULL);
                    vadds(_dst + (0), _src + (0), static_cast<float>(eps), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.38 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1824))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1824))));
                    vadds(_dst + (0), _src + (0), static_cast<float>(eps), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.39 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.40 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1888))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1888))));
                    vmuls(_dst + (0), _src + (0), static_cast<float>(0.000390625f), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.41 Vector/sqrt on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1792))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1792))));
                    vsqrt(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.42 Vector/sqrt on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1824))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1824))));
                    vsqrt(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.43 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.44 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2016))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1792))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1824))));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.24.45 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.46 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1856))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1856))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2016))));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.24.47 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.48 Vector/abs on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1952))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1856))));
                    vabs(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.49 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.50 Vector/max on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1984))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1952))));
                    vmaxs(_dst + (0), _src + (0), static_cast<float>(1e-30f), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.51 Vector/max on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2016))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1952))));
                    vmaxs(_dst + (0), _src + (0), static_cast<float>(1e-06f), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.52 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.53 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1952))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1856))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1984))));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.24.54 Vector/sqrt on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2016))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2016))));
                    vsqrt(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.55 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.56 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2016))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1952))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2016))));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.24.57 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.58 Vector/exp on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2016))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2016))));
                    vexp(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.59 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.60 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2016))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2016))));
                    vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.61 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.62 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1952))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1920))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2016))));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.24.63 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.64 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1984))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1952))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1952))));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.24.65 Vector/broadcast on V
                {
                    set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    auto* _bdst = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(0)))));
                    auto* _bsrc = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1952)))));
                    vbrcb(_bdst, _bsrc, 1, 8, 1);
                }
                // AIV:0.yes.24.66 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.67 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1984))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1984))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1888))));
                    set_vector_mask(0x0ULL, 0xFFULL);
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.24.68 Vector/broadcast on V
                {
                    set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    auto* _bdst = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(256)))));
                    auto* _bsrc = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(0)))));
                    vbrcb(_bdst, _bsrc, 1, 8, 1);
                }
                // AIV:0.yes.24.69 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.70 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1984))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1984))));
                    set_vector_mask(0x0ULL, 0xFFULL);
                    vadds(_dst + (0), _src + (0), static_cast<float>(eps), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.71 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(141568 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(256))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vmul(_dst + (0), _s0 + (0), _s1, 40, 1, 1, 1, 8, 8, 0);
                }
                // AIV:0.yes.24.72 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.73 Vector/sqrt on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1984))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1984))));
                    set_vector_mask(0x0ULL, 0xFFULL);
                    vsqrt(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.24.74 WaitFlag on V
                {
                    wait_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
                }
                // AIV:0.yes.24.75 Vector/cast on V
                {
                    __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(152064 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(141568 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vconv_f322bf16r(_dst + (0), _src + (0), 40, 1, 1, 4, 8);
                }
                // AIV:0.yes.24.76 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.77 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1984))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1952))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1984))));
                    set_vector_mask(0x0ULL, 0xFFULL);
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.24.78 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.79 Vector/broadcast on V
                {
                    set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    auto* _bdst = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(512)))));
                    auto* _bsrc = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1984)))));
                    vbrcb(_bdst, _bsrc, 1, 8, 1);
                }
                // AIV:0.yes.24.80 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.81 Vector/broadcast on V
                {
                    auto* _bdst = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(768)))));
                    auto* _bsrc = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(512)))));
                    vbrcb(_bdst, _bsrc, 1, 8, 1);
                }
                // AIV:0.yes.24.82 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.83 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(141568 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(768))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vmul(_dst + (0), _s0 + (0), _s1, 40, 1, 1, 1, 8, 8, 0);
                }
                // AIV:0.yes.24.84 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.85 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(141568 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.24.86 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.24.87 Vector/cast on V
                {
                    __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(162304 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vconv_f322bf16r(_dst + (0), _src + (0), 40, 1, 1, 4, 8);
                }
                // AIV:0.yes.24.88 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                }
                // AIV:0.yes.24.89 WaitFlag on MTE3
                {
                    wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                }
                // AIV:0.yes.24.90 UB->GM/plain on MTE3
                {
                    copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(gated + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(floor_mod(block, static_cast<int32_t>(4))) * 2560)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(152064 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.24.91 UB->GM/plain on MTE3
                {
                    copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(normalized + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(floor_mod(block, static_cast<int32_t>(4))) * 2560)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(162304 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.24.92 SetFlag on MTE3
                {
                    set_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
                }
            }
            // AIV:0.yes.25 WaitFlag on MTE2
            {
                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:0.yes.26 WaitFlag on V
            {
                wait_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
            }
        }
        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
    }
}

extern "C" bool check_ple_gate_pb_bf16_l2r_streaming_l2w_n_scalars(int32_t T, float eps) {
    return T >= static_cast<int32_t>(1) && T <= static_cast<int32_t>(65536) && (eps == 9.999999974752427e-07f);
}

extern "C" void launch_ple_gate_pb_bf16_l2r_streaming_l2w_n(int32_t T, float eps, void* key, void* query, void* value, void* kw, void* qw, void* cw, void* gated, void* normalized, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return;
    if (!check_ple_gate_pb_bf16_l2r_streaming_l2w_n_scalars(T, eps)) return;
    ple_gate_pb_bf16_l2r_streaming_l2w_n<<<block_dim, nullptr, stream>>>(T, eps, static_cast<uint8_t*>(key), static_cast<uint8_t*>(query), static_cast<uint8_t*>(value), static_cast<uint8_t*>(kw), static_cast<uint8_t*>(qw), static_cast<uint8_t*>(cw), static_cast<uint8_t*>(gated), static_cast<uint8_t*>(normalized));
}

extern "C" bool check_launch_ple_gate_pb_bf16_l2r_streaming_l2w_n(int32_t T, float eps, void* key, uint64_t key_bytes, void* query, uint64_t query_bytes, void* value, uint64_t value_bytes, void* kw, uint64_t kw_bytes, void* qw, uint64_t qw_bytes, void* cw, uint64_t cw_bytes, void* gated, uint64_t gated_bytes, void* normalized, uint64_t normalized_bytes, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return false;
    if (!check_ple_gate_pb_bf16_l2r_streaming_l2w_n_scalars(T, eps)) return false;
    uint64_t _req_key = ((static_cast<uint64_t>(T) == 0 || static_cast<uint64_t>(static_cast<int32_t>(4)) == 0 || static_cast<uint64_t>(static_cast<int32_t>(2560)) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(T) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(10240)) + (static_cast<uint64_t>(static_cast<int32_t>(4)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(2560)) + (static_cast<uint64_t>(static_cast<int32_t>(2560)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_key = reinterpret_cast<uintptr_t>(key);
    if (!_ptr_key || _ptr_key % 32 || key_bytes < _req_key || _req_key > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_key < key_bytes) return false;
    uint64_t _req_query = ((static_cast<uint64_t>(T) == 0 || static_cast<uint64_t>(static_cast<int32_t>(4)) == 0 || static_cast<uint64_t>(static_cast<int32_t>(2560)) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(T) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(10240)) + (static_cast<uint64_t>(static_cast<int32_t>(4)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(2560)) + (static_cast<uint64_t>(static_cast<int32_t>(2560)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_query = reinterpret_cast<uintptr_t>(query);
    if (!_ptr_query || _ptr_query % 32 || query_bytes < _req_query || _req_query > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_query < query_bytes) return false;
    uint64_t _req_value = ((static_cast<uint64_t>(T) == 0 || static_cast<uint64_t>(static_cast<int32_t>(2560)) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(T) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(2560)) + (static_cast<uint64_t>(static_cast<int32_t>(2560)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_value = reinterpret_cast<uintptr_t>(value);
    if (!_ptr_value || _ptr_value % 32 || value_bytes < _req_value || _req_value > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_value < value_bytes) return false;
    uint64_t _req_kw = 20480ULL;
    uintptr_t _ptr_kw = reinterpret_cast<uintptr_t>(kw);
    if (!_ptr_kw || _ptr_kw % 32 || kw_bytes < _req_kw || _req_kw > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_kw < kw_bytes) return false;
    uint64_t _req_qw = 20480ULL;
    uintptr_t _ptr_qw = reinterpret_cast<uintptr_t>(qw);
    if (!_ptr_qw || _ptr_qw % 32 || qw_bytes < _req_qw || _req_qw > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_qw < qw_bytes) return false;
    uint64_t _req_cw = 20480ULL;
    uintptr_t _ptr_cw = reinterpret_cast<uintptr_t>(cw);
    if (!_ptr_cw || _ptr_cw % 32 || cw_bytes < _req_cw || _req_cw > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_cw < cw_bytes) return false;
    uint64_t _req_gated = ((static_cast<uint64_t>(T) == 0 || static_cast<uint64_t>(static_cast<int32_t>(4)) == 0 || static_cast<uint64_t>(static_cast<int32_t>(2560)) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(T) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(10240)) + (static_cast<uint64_t>(static_cast<int32_t>(4)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(2560)) + (static_cast<uint64_t>(static_cast<int32_t>(2560)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_gated = reinterpret_cast<uintptr_t>(gated);
    if (!_ptr_gated || _ptr_gated % 32 || gated_bytes < _req_gated || _req_gated > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_gated < gated_bytes) return false;
    uint64_t _req_normalized = ((static_cast<uint64_t>(T) == 0 || static_cast<uint64_t>(static_cast<int32_t>(4)) == 0 || static_cast<uint64_t>(static_cast<int32_t>(2560)) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(T) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(10240)) + (static_cast<uint64_t>(static_cast<int32_t>(4)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(2560)) + (static_cast<uint64_t>(static_cast<int32_t>(2560)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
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
extern "C" bool launch_checked_ple_gate_pb_bf16_l2r_streaming_l2w_n(int32_t T, float eps, void* key, uint64_t key_bytes, void* query, uint64_t query_bytes, void* value, uint64_t value_bytes, void* kw, uint64_t kw_bytes, void* qw, uint64_t qw_bytes, void* cw, uint64_t cw_bytes, void* gated, uint64_t gated_bytes, void* normalized, uint64_t normalized_bytes, uint32_t block_dim, void* stream) {
    if (!check_launch_ple_gate_pb_bf16_l2r_streaming_l2w_n(T, eps, key, key_bytes, query, query_bytes, value, value_bytes, kw, kw_bytes, qw, qw_bytes, cw, cw_bytes, gated, gated_bytes, normalized, normalized_bytes, block_dim, stream)) return false;
    ple_gate_pb_bf16_l2r_streaming_l2w_n<<<block_dim, nullptr, stream>>>(T, eps, static_cast<uint8_t*>(key), static_cast<uint8_t*>(query), static_cast<uint8_t*>(value), static_cast<uint8_t*>(kw), static_cast<uint8_t*>(qw), static_cast<uint8_t*>(cw), static_cast<uint8_t*>(gated), static_cast<uint8_t*>(normalized));
    return true;
}
