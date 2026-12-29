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
// Auto-generated standalone Ascend 910C Bare-CCE kernel for ple_gate (wt_bf16).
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

extern "C" __global__ __vector__ __aicore__ void ple_gate_wt_bf16_l2r_streaming_l2w_n(int32_t T, float eps, GM_ADDR key, GM_ADDR query, GM_ADDR value, GM_ADDR kw, GM_ADDR qw, GM_ADDR cw, GM_ADDR gated, GM_ADDR normalized) {
    using namespace AscendC;
    KERNEL_TASK_TYPE_DEFAULT(KERNEL_TYPE_AIV_ONLY);
#if defined(__CCE_AICORE__) && !defined(__DAV_C220_VEC__) && !(defined(__CCE_AICORE_ENABLE_MIX__) && __CCE_AICORE__ == 220)
#error "Pure-AIV dav-2201-bare kernel 'ple_gate_wt_bf16_l2r_streaming_l2w_n' requires --cce-aicore-arch=dav-c220-vec (or --npu-arch=dav-2201)"
#endif
    if ASCEND_IS_AIV {
        set_mask_norm();
        const uintptr_t _cake_l2_off_disable = reinterpret_cast<uintptr_t>(AscendC::L2CacheAlter<uint8_t, AscendC::CacheRwMode::READ>(reinterpret_cast<__gm__ uint8_t*>(static_cast<uintptr_t>(0)), AscendC::CacheMode::CACHE_MODE_DISABLE));
        const int32_t block = GetBlockIdx();
        const int32_t sub = 0;
        const int32_t group = block;
        const int32_t rank = 0;
        if ((block < T)) {
            // AIV:0.yes.0 Vector/fill on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3520))));
                set_vector_mask(0x0ULL, 0xFFULL);
                vector_dup(_dst + (0), static_cast<float>(1.0f), 1, 1, 1, 8, 8);
            }
            // AIV:0.yes.1 Vector/fill on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3392))));
                vector_dup(_dst + (0), static_cast<float>(0.0f), 1, 1, 1, 8, 8);
            }
            // AIV:0.yes.2 Vector/fill on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3424))));
                vector_dup(_dst + (0), static_cast<float>(0.0f), 1, 1, 1, 8, 8);
            }
            // AIV:0.yes.3 Vector/fill on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3456))));
                vector_dup(_dst + (0), static_cast<float>(0.0f), 1, 1, 1, 8, 8);
            }
            // AIV:0.yes.4 Vector/fill on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3488))));
                vector_dup(_dst + (0), static_cast<float>(0.0f), 1, 1, 1, 8, 8);
            }
            // AIV:0.yes.5 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(kw + (0)), 0, 1, 160, 0, 0);
            }
            // AIV:0.yes.6 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(qw + (0)), 0, 1, 160, 0, 0);
            }
            // AIV:0.yes.7 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(cw + (0)), 0, 1, 160, 0, 0);
            }
            // AIV:0.yes.8 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_V, EVENT_ID4);
            }
            // AIV:0.yes.9 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(kw + (((static_cast<int64_t>(static_cast<int32_t>(1)) * 2560)) * 16 / 8)), 0, 1, 160, 0, 0);
            }
            // AIV:0.yes.10 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(qw + (((static_cast<int64_t>(static_cast<int32_t>(1)) * 2560)) * 16 / 8)), 0, 1, 160, 0, 0);
            }
            // AIV:0.yes.11 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(cw + (((static_cast<int64_t>(static_cast<int32_t>(1)) * 2560)) * 16 / 8)), 0, 1, 160, 0, 0);
            }
            // AIV:0.yes.12 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_V, EVENT_ID5);
            }
            // AIV:0.yes.13 WaitFlag on V
            {
                wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID4);
            }
            // AIV:0.yes.14 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
            }
            // AIV:0.yes.15 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
            }
            // AIV:0.yes.16 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
            }
            // AIV:0.yes.17 SetFlag on V
            {
                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID4);
            }
            // AIV:0.yes.18 WaitFlag on MTE2
            {
                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID4);
            }
            // AIV:0.yes.19 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(kw + (((static_cast<int64_t>(static_cast<int32_t>(2)) * 2560)) * 16 / 8)), 0, 1, 160, 0, 0);
            }
            // AIV:0.yes.20 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(qw + (((static_cast<int64_t>(static_cast<int32_t>(2)) * 2560)) * 16 / 8)), 0, 1, 160, 0, 0);
            }
            // AIV:0.yes.21 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(cw + (((static_cast<int64_t>(static_cast<int32_t>(2)) * 2560)) * 16 / 8)), 0, 1, 160, 0, 0);
            }
            // AIV:0.yes.22 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_V, EVENT_ID4);
            }
            // AIV:0.yes.23 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.yes.24 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 40, 1, 1, 8, 8);
            }
            // AIV:0.yes.25 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 40, 1, 1, 8, 8);
            }
            // AIV:0.yes.26 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 40, 1, 1, 8, 8);
            }
            // AIV:0.yes.27 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.yes.28 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
            }
            // AIV:0.yes.29 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.yes.30 WaitFlag on V
            {
                wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID5);
            }
            // AIV:0.yes.31 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
            }
            // AIV:0.yes.32 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
            }
            // AIV:0.yes.33 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
            }
            // AIV:0.yes.34 SetFlag on V
            {
                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID5);
            }
            // AIV:0.yes.35 WaitFlag on MTE2
            {
                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID5);
            }
            // AIV:0.yes.36 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(kw + (((static_cast<int64_t>(static_cast<int32_t>(3)) * 2560)) * 16 / 8)), 0, 1, 160, 0, 0);
            }
            // AIV:0.yes.37 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(qw + (((static_cast<int64_t>(static_cast<int32_t>(3)) * 2560)) * 16 / 8)), 0, 1, 160, 0, 0);
            }
            // AIV:0.yes.38 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(cw + (((static_cast<int64_t>(static_cast<int32_t>(3)) * 2560)) * 16 / 8)), 0, 1, 160, 0, 0);
            }
            // AIV:0.yes.39 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_V, EVENT_ID5);
            }
            // AIV:0.yes.40 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.yes.41 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 40, 1, 1, 8, 8);
            }
            // AIV:0.yes.42 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 40, 1, 1, 8, 8);
            }
            // AIV:0.yes.43 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + ((static_cast<int64_t>(static_cast<int32_t>(1)) * 2560)) * 32 / 8));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 40, 1, 1, 8, 8);
            }
            // AIV:0.yes.44 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.yes.45 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + ((static_cast<int64_t>(static_cast<int32_t>(1)) * 2560)) * 32 / 8));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
            }
            // AIV:0.yes.46 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.yes.47 WaitFlag on V
            {
                wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID4);
            }
            // AIV:0.yes.48 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
            }
            // AIV:0.yes.49 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
            }
            // AIV:0.yes.50 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
            }
            // AIV:0.yes.51 SetFlag on V
            {
                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID4);
            }
            // AIV:0.yes.52 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.yes.53 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 40, 1, 1, 8, 8);
            }
            // AIV:0.yes.54 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 40, 1, 1, 8, 8);
            }
            // AIV:0.yes.55 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + ((static_cast<int64_t>(static_cast<int32_t>(2)) * 2560)) * 32 / 8));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 40, 1, 1, 8, 8);
            }
            // AIV:0.yes.56 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.yes.57 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + ((static_cast<int64_t>(static_cast<int32_t>(2)) * 2560)) * 32 / 8));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
            }
            // AIV:0.yes.58 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.yes.59 WaitFlag on V
            {
                wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID5);
            }
            // AIV:0.yes.60 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
            }
            // AIV:0.yes.61 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
            }
            // AIV:0.yes.62 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
            }
            // AIV:0.yes.63 SetFlag on V
            {
                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID5);
            }
            // AIV:0.yes.64 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.yes.65 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 40, 1, 1, 8, 8);
            }
            // AIV:0.yes.66 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 40, 1, 1, 8, 8);
            }
            // AIV:0.yes.67 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + ((static_cast<int64_t>(static_cast<int32_t>(3)) * 2560)) * 32 / 8));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 40, 1, 1, 8, 8);
            }
            // AIV:0.yes.68 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.yes.69 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + ((static_cast<int64_t>(static_cast<int32_t>(3)) * 2560)) * 32 / 8));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
            }
            // AIV:0.yes.70 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.yes.71 WaitFlag on MTE2
            {
                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID4);
            }
            // AIV:0.yes.72 WaitFlag on MTE2
            {
                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID5);
            }
            // AIV:0.yes.73 SetFlag on V
            {
                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:0.yes.74 SetFlag on V
            {
                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID1);
            }
            // AIV:0.yes.75 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
            }
            // AIV:0.yes.76 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_V, EVENT_ID1);
            }
            const int32_t _stop_0 = T;
            const int32_t _step_0 = static_cast<int32_t>(48);
            for (int32_t t = block; (_step_0 > 0 ? t < _stop_0 : t > _stop_0); t += _step_0) {
                // AIV:0.yes.77.0 WaitFlag on MTE2
                {
                    wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
                }
                // AIV:0.yes.77.1 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(107520 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(value + (((static_cast<int64_t>(t) * 2560)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.2 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(key + (((static_cast<int64_t>(t) * 10240)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.3 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(query + (((static_cast<int64_t>(t) * 10240)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.4 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:0.yes.77.5 WaitFlag on MTE2
                {
                    wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID1);
                }
                // AIV:0.yes.77.6 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(key + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(static_cast<int32_t>(1)) * 2560)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.7 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(query + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(static_cast<int32_t>(1)) * 2560)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.8 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_V, EVENT_ID1);
                }
                // AIV:0.yes.77.9 WaitFlag on V
                {
                    wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:0.yes.77.10 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(107520 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
                }
                // AIV:0.yes.77.11 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                    vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
                }
                // AIV:0.yes.77.12 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                    vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
                }
                // AIV:0.yes.77.13 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
                }
                // AIV:0.yes.77.14 WaitFlag on MTE2
                {
                    wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
                }
                // AIV:0.yes.77.15 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(key + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(static_cast<int32_t>(2)) * 2560)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.16 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(query + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(static_cast<int32_t>(2)) * 2560)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.17 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:0.yes.77.18 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.19 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.20 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.21 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.77.22 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.23 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.24 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.25 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.26 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.27 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.28 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.29 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(1280))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.77.30 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(6400))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.77.31 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(11520))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.77.32 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.33 WaitFlag on V
                {
                    wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID1);
                }
                // AIV:0.yes.77.34 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
                }
                // AIV:0.yes.77.35 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                    vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
                }
                // AIV:0.yes.77.36 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE2, EVENT_ID1);
                }
                // AIV:0.yes.77.37 WaitFlag on MTE2
                {
                    wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID1);
                }
                // AIV:0.yes.77.38 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(key + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(static_cast<int32_t>(3)) * 2560)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.39 GM->UB/plain on MTE2
                {
                    copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(reinterpret_cast<uintptr_t>(reinterpret_cast<__gm__ bfloat16_t*>(query + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(static_cast<int32_t>(3)) * 2560)) * 16 / 8))) + _cake_l2_off_disable), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.40 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_V, EVENT_ID1);
                }
                // AIV:0.yes.77.41 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.42 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.43 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.44 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.45 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.46 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + ((static_cast<int64_t>(static_cast<int32_t>(1)) * 2560)) * 32 / 8));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.47 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.48 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(2560))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.77.49 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(7680))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.77.50 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(12800))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.77.51 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.52 WaitFlag on V
                {
                    wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:0.yes.77.53 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
                }
                // AIV:0.yes.77.54 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                    vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
                }
                // AIV:0.yes.77.55 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
                }
                // AIV:0.yes.77.56 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.57 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.58 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.59 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.60 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.61 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + ((static_cast<int64_t>(static_cast<int32_t>(2)) * 2560)) * 32 / 8));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.62 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.63 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(3840))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.77.64 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(8960))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.77.65 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(14080))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.77.66 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.67 WaitFlag on V
                {
                    wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID1);
                }
                // AIV:0.yes.77.68 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40960 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
                }
                // AIV:0.yes.77.69 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(51200 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                    vconv_bf162f32(_dst + (0), _src + (0), 40, 1, 1, 8, 4);
                }
                // AIV:0.yes.77.70 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE2, EVENT_ID1);
                }
                // AIV:0.yes.77.71 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.72 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.73 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.74 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.75 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.76 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + ((static_cast<int64_t>(static_cast<int32_t>(3)) * 2560)) * 32 / 8));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.77 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.78 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(5120))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.77.79 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(10240))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.77.80 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(15360))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 40, 1, 1, 8);
                }
                // AIV:0.yes.77.81 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.82 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3200))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 5, 1, 1, 8);
                }
                // AIV:0.yes.77.83 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(1280))));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1280))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 20, 1, 1, 8);
                }
                // AIV:0.yes.77.84 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(6400))));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1920))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 20, 1, 1, 8);
                }
                // AIV:0.yes.77.85 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(112640 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16640 + static_cast<int64_t>(static_cast<int32_t>(11520))));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2560))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vcgadd(_gr_dst + 0, _gr_src + 0, 20, 1, 1, 8);
                }
                // AIV:0.yes.77.86 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.87 Reduce/sum on V
                {
                    auto _in = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3200))));
                    auto _out = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3488))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFULL);
                    vcadd(_out + 0, _in + 0, 1, 1, 1, 8, 0);
                }
                // AIV:0.yes.77.88 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1280))));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3392))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFULL);
                    vcadd(_gr_dst + 0, _gr_src + 0, 4, 1, 1, 5, 0);
                }
                // AIV:0.yes.77.89 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1920))));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3424))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFULL);
                    vcadd(_gr_dst + 0, _gr_src + 0, 4, 1, 1, 5, 0);
                }
                // AIV:0.yes.77.90 Reduce/sum on V
                {
                    auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(2560))));
                    auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3456))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFULL);
                    vcadd(_gr_dst + 0, _gr_src + 0, 4, 1, 1, 5, 0);
                }
                // AIV:0.yes.77.91 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.92 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3488))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3488))));
                    set_vector_mask(0x0ULL, 0xFFULL);
                    vmuls(_dst + (0), _src + (0), static_cast<float>(0.000390625f), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.93 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3392))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3392))));
                    vmuls(_dst + (0), _src + (0), static_cast<float>(0.000390625f), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.94 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3424))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3424))));
                    vmuls(_dst + (0), _src + (0), static_cast<float>(0.000390625f), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.95 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3456))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3456))));
                    vmuls(_dst + (0), _src + (0), static_cast<float>(-0.01976423537605237f), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.96 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.97 Vector/broadcast on V
                {
                    set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    auto* _bdst = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1024)))));
                    auto* _bsrc = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3488)))));
                    vbrcb(_bdst, _bsrc, 1, 8, 1);
                }
                // AIV:0.yes.77.98 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3392))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3392))));
                    set_vector_mask(0x0ULL, 0xFFULL);
                    vadds(_dst + (0), _src + (0), static_cast<float>(eps), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.99 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3424))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3424))));
                    vadds(_dst + (0), _src + (0), static_cast<float>(eps), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.100 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.101 Vector/sqrt on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3392))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3392))));
                    vsqrt(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.102 Vector/sqrt on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3424))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3424))));
                    vsqrt(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.103 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.104 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3616))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3392))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3424))));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.105 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.106 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3456))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3456))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3616))));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.107 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.108 Vector/abs on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3552))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3456))));
                    vabs(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.109 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.110 Vector/max on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3584))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3552))));
                    vmaxs(_dst + (0), _src + (0), static_cast<float>(1e-30f), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.111 Vector/max on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3616))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3552))));
                    vmaxs(_dst + (0), _src + (0), static_cast<float>(1e-06f), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.112 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.113 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3552))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3456))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3584))));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.114 Vector/sqrt on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3616))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3616))));
                    vsqrt(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.115 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.116 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3616))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3552))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3616))));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.117 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.118 Vector/exp on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3616))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3616))));
                    vexp(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.119 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.120 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3616))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3616))));
                    vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.121 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.122 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3552))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3520))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3616))));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.123 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.124 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3584))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3552))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3552))));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.125 Vector/broadcast on V
                {
                    set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    auto* _bdst = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(0)))));
                    auto* _bsrc = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3552)))));
                    vbrcb(_bdst, _bsrc, 1, 8, 1);
                }
                // AIV:0.yes.77.126 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.127 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3584))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3584))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(1024))));
                    set_vector_mask(0x0ULL, 0xFFULL);
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.128 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.129 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3584))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3584))));
                    vadds(_dst + (0), _src + (0), static_cast<float>(eps), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.130 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.131 Vector/sqrt on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3584))));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3584))));
                    vsqrt(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                }
                // AIV:0.yes.77.132 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.133 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3584))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3552))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3584))));
                    vdiv(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.134 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.135 Vector/broadcast on V
                {
                    set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    auto* _bdst = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(256)))));
                    auto* _bsrc = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(3584)))));
                    vbrcb(_bdst, _bsrc, 1, 8, 1);
                }
                // AIV:0.yes.77.136 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.137 Vector/broadcast on V
                {
                    auto* _bdst = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(512)))));
                    auto* _bsrc = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(0)))));
                    vbrcb(_bdst, _bsrc, 1, 8, 1);
                }
                // AIV:0.yes.77.138 Vector/broadcast on V
                {
                    auto* _bdst = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(768)))));
                    auto* _bsrc = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(256)))));
                    vbrcb(_bdst, _bsrc, 1, 8, 1);
                }
                // AIV:0.yes.77.139 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.140 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(512))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vmul(_dst + (0), _s0 + (0), _s1, 40, 1, 1, 1, 8, 8, 0);
                }
                // AIV:0.yes.77.141 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(768))));
                    vmul(_dst + (0), _s0 + (0), _s1, 40, 1, 1, 1, 8, 8, 0);
                }
                // AIV:0.yes.77.142 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.143 WaitFlag on V
                {
                    wait_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
                }
                // AIV:0.yes.77.144 Vector/cast on V
                {
                    __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vconv_f322bf16r(_dst + (0), _src + (0), 40, 1, 1, 4, 8);
                }
                // AIV:0.yes.77.145 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + 0));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.146 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.147 Vector/cast on V
                {
                    __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(182272 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vconv_f322bf16r(_dst + (0), _src + (0), 40, 1, 1, 4, 8);
                }
                // AIV:0.yes.77.148 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                }
                // AIV:0.yes.77.149 WaitFlag on MTE3
                {
                    wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                }
                // AIV:0.yes.77.150 UB->GM/plain on MTE3
                {
                    copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(gated + (((static_cast<int64_t>(t) * 10240)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.151 UB->GM/plain on MTE3
                {
                    copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(normalized + (((static_cast<int64_t>(t) * 10240)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(182272 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.152 SetFlag on MTE3
                {
                    set_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
                }
                // AIV:0.yes.77.153 Vector/broadcast on V
                {
                    set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    auto* _bdst = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(512)))));
                    auto* _bsrc = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(32)))));
                    vbrcb(_bdst, _bsrc, 1, 8, 1);
                }
                // AIV:0.yes.77.154 Vector/broadcast on V
                {
                    auto* _bdst = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(768)))));
                    auto* _bsrc = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(288)))));
                    vbrcb(_bdst, _bsrc, 1, 8, 1);
                }
                // AIV:0.yes.77.155 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.156 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(512))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vmul(_dst + (0), _s0 + (0), _s1, 40, 1, 1, 1, 8, 8, 0);
                }
                // AIV:0.yes.77.157 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(768))));
                    vmul(_dst + (0), _s0 + (0), _s1, 40, 1, 1, 1, 8, 8, 0);
                }
                // AIV:0.yes.77.158 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.159 WaitFlag on V
                {
                    wait_flag(PIPE_MTE3, PIPE_V, EVENT_ID1);
                }
                // AIV:0.yes.77.160 Vector/cast on V
                {
                    __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vconv_f322bf16r(_dst + (0), _src + (0), 40, 1, 1, 4, 8);
                }
                // AIV:0.yes.77.161 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + ((static_cast<int64_t>(static_cast<int32_t>(1)) * 2560)) * 32 / 8));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.162 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.163 Vector/cast on V
                {
                    __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(182272 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vconv_f322bf16r(_dst + (0), _src + (0), 40, 1, 1, 4, 8);
                }
                // AIV:0.yes.77.164 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE3, EVENT_ID1);
                }
                // AIV:0.yes.77.165 WaitFlag on MTE3
                {
                    wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID1);
                }
                // AIV:0.yes.77.166 UB->GM/plain on MTE3
                {
                    copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(gated + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(static_cast<int32_t>(1)) * 2560)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.167 UB->GM/plain on MTE3
                {
                    copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(normalized + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(static_cast<int32_t>(1)) * 2560)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(182272 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.168 SetFlag on MTE3
                {
                    set_flag(PIPE_MTE3, PIPE_V, EVENT_ID1);
                }
                // AIV:0.yes.77.169 Vector/broadcast on V
                {
                    set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    auto* _bdst = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(512)))));
                    auto* _bsrc = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(64)))));
                    vbrcb(_bdst, _bsrc, 1, 8, 1);
                }
                // AIV:0.yes.77.170 Vector/broadcast on V
                {
                    auto* _bdst = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(768)))));
                    auto* _bsrc = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(320)))));
                    vbrcb(_bdst, _bsrc, 1, 8, 1);
                }
                // AIV:0.yes.77.171 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.172 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(512))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vmul(_dst + (0), _s0 + (0), _s1, 40, 1, 1, 1, 8, 8, 0);
                }
                // AIV:0.yes.77.173 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(768))));
                    vmul(_dst + (0), _s0 + (0), _s1, 40, 1, 1, 1, 8, 8, 0);
                }
                // AIV:0.yes.77.174 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.175 WaitFlag on V
                {
                    wait_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
                }
                // AIV:0.yes.77.176 Vector/cast on V
                {
                    __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vconv_f322bf16r(_dst + (0), _src + (0), 40, 1, 1, 4, 8);
                }
                // AIV:0.yes.77.177 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + ((static_cast<int64_t>(static_cast<int32_t>(2)) * 2560)) * 32 / 8));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.178 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.179 Vector/cast on V
                {
                    __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(182272 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vconv_f322bf16r(_dst + (0), _src + (0), 40, 1, 1, 4, 8);
                }
                // AIV:0.yes.77.180 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                }
                // AIV:0.yes.77.181 WaitFlag on MTE3
                {
                    wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                }
                // AIV:0.yes.77.182 UB->GM/plain on MTE3
                {
                    copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(gated + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(static_cast<int32_t>(2)) * 2560)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.183 UB->GM/plain on MTE3
                {
                    copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(normalized + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(static_cast<int32_t>(2)) * 2560)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(182272 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0)), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.184 SetFlag on MTE3
                {
                    set_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
                }
                // AIV:0.yes.77.185 Vector/broadcast on V
                {
                    set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    auto* _bdst = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(512)))));
                    auto* _bsrc = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(96)))));
                    vbrcb(_bdst, _bsrc, 1, 8, 1);
                }
                // AIV:0.yes.77.186 Vector/broadcast on V
                {
                    auto* _bdst = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(768)))));
                    auto* _bsrc = reinterpret_cast<__ubuf__ uint32_t*>(reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(352)))));
                    vbrcb(_bdst, _bsrc, 1, 8, 1);
                }
                // AIV:0.yes.77.187 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.188 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(512))));
                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                    vmul(_dst + (0), _s0 + (0), _s1, 40, 1, 1, 1, 8, 8, 0);
                }
                // AIV:0.yes.77.189 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + static_cast<int64_t>(static_cast<int32_t>(0))));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(61440 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(768))));
                    vmul(_dst + (0), _s0 + (0), _s1, 40, 1, 1, 1, 8, 8, 0);
                }
                // AIV:0.yes.77.190 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.191 WaitFlag on V
                {
                    wait_flag(PIPE_MTE3, PIPE_V, EVENT_ID1);
                }
                // AIV:0.yes.77.192 Vector/cast on V
                {
                    __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(76032 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vconv_f322bf16r(_dst + (0), _src + (0), 40, 1, 1, 4, 8);
                }
                // AIV:0.yes.77.193 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(97024 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 40960 + ((static_cast<int64_t>(static_cast<int32_t>(3)) * 2560)) * 32 / 8));
                    vmul(_dst + (0), _s0 + (0), _s1 + (0), 40, 1, 1, 1, 8, 8, 8);
                }
                // AIV:0.yes.77.194 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:0.yes.77.195 Vector/cast on V
                {
                    __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(182272 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(86528 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + 0));
                    vconv_f322bf16r(_dst + (0), _src + (0), 40, 1, 1, 4, 8);
                }
                // AIV:0.yes.77.196 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE3, EVENT_ID1);
                }
                // AIV:0.yes.77.197 WaitFlag on MTE3
                {
                    wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID1);
                }
                // AIV:0.yes.77.198 UB->GM/plain on MTE3
                {
                    copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(gated + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(static_cast<int32_t>(3)) * 2560)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(172032 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.199 UB->GM/plain on MTE3
                {
                    copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(normalized + (((static_cast<int64_t>(t) * 10240) + (static_cast<int64_t>(static_cast<int32_t>(3)) * 2560)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(182272 + static_cast<int64_t>(static_cast<int32_t>(1)) * 5120 + 0)), 0, 1, 160, 0, 0);
                }
                // AIV:0.yes.77.200 SetFlag on MTE3
                {
                    set_flag(PIPE_MTE3, PIPE_V, EVENT_ID1);
                }
            }
            // AIV:0.yes.78 WaitFlag on MTE2
            {
                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:0.yes.79 WaitFlag on MTE2
            {
                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID1);
            }
            // AIV:0.yes.80 WaitFlag on V
            {
                wait_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
            }
            // AIV:0.yes.81 WaitFlag on V
            {
                wait_flag(PIPE_MTE3, PIPE_V, EVENT_ID1);
            }
        }
        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
    }
}

extern "C" bool check_ple_gate_wt_bf16_l2r_streaming_l2w_n_scalars(int32_t T, float eps) {
    return T >= static_cast<int32_t>(1) && T <= static_cast<int32_t>(65536) && (eps == 9.999999974752427e-07f);
}

extern "C" void launch_ple_gate_wt_bf16_l2r_streaming_l2w_n(int32_t T, float eps, void* key, void* query, void* value, void* kw, void* qw, void* cw, void* gated, void* normalized, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return;
    if (!check_ple_gate_wt_bf16_l2r_streaming_l2w_n_scalars(T, eps)) return;
    ple_gate_wt_bf16_l2r_streaming_l2w_n<<<block_dim, nullptr, stream>>>(T, eps, static_cast<uint8_t*>(key), static_cast<uint8_t*>(query), static_cast<uint8_t*>(value), static_cast<uint8_t*>(kw), static_cast<uint8_t*>(qw), static_cast<uint8_t*>(cw), static_cast<uint8_t*>(gated), static_cast<uint8_t*>(normalized));
}

extern "C" bool check_launch_ple_gate_wt_bf16_l2r_streaming_l2w_n(int32_t T, float eps, void* key, uint64_t key_bytes, void* query, uint64_t query_bytes, void* value, uint64_t value_bytes, void* kw, uint64_t kw_bytes, void* qw, uint64_t qw_bytes, void* cw, uint64_t cw_bytes, void* gated, uint64_t gated_bytes, void* normalized, uint64_t normalized_bytes, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return false;
    if (!check_ple_gate_wt_bf16_l2r_streaming_l2w_n_scalars(T, eps)) return false;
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
extern "C" bool launch_checked_ple_gate_wt_bf16_l2r_streaming_l2w_n(int32_t T, float eps, void* key, uint64_t key_bytes, void* query, uint64_t query_bytes, void* value, uint64_t value_bytes, void* kw, uint64_t kw_bytes, void* qw, uint64_t qw_bytes, void* cw, uint64_t cw_bytes, void* gated, uint64_t gated_bytes, void* normalized, uint64_t normalized_bytes, uint32_t block_dim, void* stream) {
    if (!check_launch_ple_gate_wt_bf16_l2r_streaming_l2w_n(T, eps, key, key_bytes, query, query_bytes, value, value_bytes, kw, kw_bytes, qw, qw_bytes, cw, cw_bytes, gated, gated_bytes, normalized, normalized_bytes, block_dim, stream)) return false;
    ple_gate_wt_bf16_l2r_streaming_l2w_n<<<block_dim, nullptr, stream>>>(T, eps, static_cast<uint8_t*>(key), static_cast<uint8_t*>(query), static_cast<uint8_t*>(value), static_cast<uint8_t*>(kw), static_cast<uint8_t*>(qw), static_cast<uint8_t*>(cw), static_cast<uint8_t*>(gated), static_cast<uint8_t*>(normalized));
    return true;
}
