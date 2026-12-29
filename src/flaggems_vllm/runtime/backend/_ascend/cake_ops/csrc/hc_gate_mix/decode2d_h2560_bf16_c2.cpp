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
// Auto-generated standalone Ascend 910C Bare-CCE kernel for hc_gate_mix (decode2d_h2560_bf16_c2).
// Target: dav-2201-bare (--cce-aicore-arch=dav-c220-vec), block_dim=40.
// Provenance: FlagEvoCompiler CakeIR commit 7b6dd187.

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

extern "C" __global__ __vector__ __aicore__ void hc_gate_mix_dec2d_bf16_h2560_th512_db1_c40(int32_t N, GM_ADDR x, GM_ADDR gate, GM_ADDR y) {
    using namespace AscendC;
    KERNEL_TASK_TYPE_DEFAULT(KERNEL_TYPE_AIV_ONLY);
#if defined(__CCE_AICORE__) && !defined(__DAV_C220_VEC__) && !(defined(__CCE_AICORE_ENABLE_MIX__) && __CCE_AICORE__ == 220)
#error "Pure-AIV dav-2201-bare kernel 'hc_gate_mix_dec2d_bf16_h2560_th512_db1_c40' requires --cce-aicore-arch=dav-c220-vec (or --npu-arch=dav-2201)"
#endif
    if ASCEND_IS_AIV {
        set_mask_norm();
        const int32_t block = GetBlockIdx();
        const int32_t sub = 0;
        const int32_t group = block;
        const int32_t rank = 0;
        const int32_t _stop_0 = (N * static_cast<int32_t>(5));
        const int32_t _step_0 = static_cast<int32_t>(40);
        for (int32_t t = block; (_step_0 > 0 ? t < _stop_0 : t > _stop_0); t += _step_0) {
            // AIV:0.0 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(x + (((static_cast<int64_t>(floor_div(t, static_cast<int32_t>(5))) * 10240) + (static_cast<int64_t>((floor_mod(t, static_cast<int32_t>(5)) * static_cast<int32_t>(512))) * 1)) * 16 / 8)), 0, 4, 32, 128, 0);
            }
            // AIV:0.1 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(gate + (((static_cast<int64_t>(floor_div(t, static_cast<int32_t>(5))) * 10240) + (static_cast<int64_t>((floor_mod(t, static_cast<int32_t>(5)) * static_cast<int32_t>(512))) * 1)) * 16 / 8)), 0, 4, 32, 128, 0);
            }
            // AIV:0.2 SetFlag on MTE2
            {
                set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
            }
            // AIV:0.3 WaitFlag on V
            {
                wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
            }
            // AIV:0.4 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(69632 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(0))));
                set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                vconv_bf162f32(_dst + (0), _src + (0), 32, 1, 1, 8, 4);
            }
            // AIV:0.5 Vector/cast on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + static_cast<int64_t>(static_cast<int32_t>(0))));
                vconv_bf162f32(_dst + (0), _src + (0), 32, 1, 1, 8, 4);
            }
            // AIV:0.6 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.7 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(7168 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                vmuls(_dst + (0), _src + (0), static_cast<float>(-1.0f), 32, 1, 1, 8, 8);
            }
            // AIV:0.8 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.9 Vector/exp on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(7168 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                vexp(_dst + (0), _src + (0), 32, 1, 1, 8, 8);
            }
            // AIV:0.10 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.11 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(7168 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 32, 1, 1, 8, 8);
            }
            // AIV:0.12 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.13 Vector/div on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(69632 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(7168 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                vdiv(_dst + (0), _s0 + (0), _s1 + (0), 32, 1, 1, 1, 8, 8, 8);
            }
            // AIV:0.14 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.15 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(69632 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + ((static_cast<int64_t>(static_cast<int32_t>(1024)) * 1)) * 32 / 8));
                vadd(_dst + (0), _s0 + (0), _s1 + (0), 16, 1, 1, 1, 8, 8, 8);
            }
            // AIV:0.16 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.17 Vector/add on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(5120 + static_cast<int64_t>(static_cast<int32_t>(0)) * 2048 + 0));
                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(69632 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(69632 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + ((static_cast<int64_t>(static_cast<int32_t>(512)) * 1)) * 32 / 8));
                vadd(_dst + (0), _s0 + (0), _s1 + (0), 8, 1, 1, 1, 8, 8, 8);
            }
            // AIV:0.18 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.19 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(69632 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(5120 + static_cast<int64_t>(static_cast<int32_t>(0)) * 2048 + 0));
                vmuls(_dst + (0), _src + (0), static_cast<float>(0.25f), 8, 1, 1, 8, 8);
            }
            // AIV:0.20 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:0.21 Vector/cast on V
            {
                __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(4096 + static_cast<int64_t>(static_cast<int32_t>(0)) * 1024 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(69632 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                vconv_f322bf16r(_dst + (0), _src + (0), 8, 1, 1, 4, 8);
            }
            // AIV:0.22 SetFlag on V
            {
                set_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
            }
            // AIV:0.23 WaitFlag on MTE3
            {
                wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
            }
            // AIV:0.24 UB->GM/plain on MTE3
            {
                copy_ubuf_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(y + (((static_cast<int64_t>(floor_div(t, static_cast<int32_t>(5))) * 2560) + (static_cast<int64_t>((floor_mod(t, static_cast<int32_t>(5)) * static_cast<int32_t>(512))) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(4096 + static_cast<int64_t>(static_cast<int32_t>(0)) * 1024 + 0)), 0, 1, 32, 0, 0);
            }
            // AIV:0.25 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:0.26 WaitFlag on MTE2
            {
                wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
            }
        }
        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
    }
}

extern "C" bool check_hc_gate_mix_dec2d_bf16_h2560_th512_db1_c40_scalars(int32_t N) {
    return N >= static_cast<int32_t>(1) && N <= static_cast<int32_t>(4096);
}

extern "C" void launch_hc_gate_mix_dec2d_bf16_h2560_th512_db1_c40(int32_t N, void* x, void* gate, void* y, uint32_t block_dim, void* stream) {
    if (block_dim != 40) return;
    if (!check_hc_gate_mix_dec2d_bf16_h2560_th512_db1_c40_scalars(N)) return;
    hc_gate_mix_dec2d_bf16_h2560_th512_db1_c40<<<block_dim, nullptr, stream>>>(N, static_cast<uint8_t*>(x), static_cast<uint8_t*>(gate), static_cast<uint8_t*>(y));
}

extern "C" bool check_launch_hc_gate_mix_dec2d_bf16_h2560_th512_db1_c40(int32_t N, void* x, uint64_t x_bytes, void* gate, uint64_t gate_bytes, void* y, uint64_t y_bytes, uint32_t block_dim, void* stream) {
    if (block_dim != 40) return false;
    if (!check_hc_gate_mix_dec2d_bf16_h2560_th512_db1_c40_scalars(N)) return false;
    uint64_t _req_x = ((static_cast<uint64_t>(N) == 0 || static_cast<uint64_t>(static_cast<int32_t>(4)) == 0 || static_cast<uint64_t>(static_cast<int32_t>(2560)) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(N) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(10240)) + (static_cast<uint64_t>(static_cast<int32_t>(4)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(2560)) + (static_cast<uint64_t>(static_cast<int32_t>(2560)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_x = reinterpret_cast<uintptr_t>(x);
    if (!_ptr_x || _ptr_x % 32 || x_bytes < _req_x || _req_x > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_x < x_bytes) return false;
    uint64_t _req_gate = ((static_cast<uint64_t>(N) == 0 || static_cast<uint64_t>(static_cast<int32_t>(4)) == 0 || static_cast<uint64_t>(static_cast<int32_t>(2560)) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(N) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(10240)) + (static_cast<uint64_t>(static_cast<int32_t>(4)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(2560)) + (static_cast<uint64_t>(static_cast<int32_t>(2560)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_gate = reinterpret_cast<uintptr_t>(gate);
    if (!_ptr_gate || _ptr_gate % 32 || gate_bytes < _req_gate || _req_gate > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_gate < gate_bytes) return false;
    uint64_t _req_y = ((static_cast<uint64_t>(N) == 0 || static_cast<uint64_t>(static_cast<int32_t>(2560)) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(N) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(2560)) + (static_cast<uint64_t>(static_cast<int32_t>(2560)) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_y = reinterpret_cast<uintptr_t>(y);
    if (!_ptr_y || _ptr_y % 32 || y_bytes < _req_y || _req_y > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_y < y_bytes) return false;
    if (_ptr_x <= _ptr_y ? _ptr_y - _ptr_x < _req_x : _ptr_x - _ptr_y < _req_y) return false;
    if (_ptr_gate <= _ptr_y ? _ptr_y - _ptr_gate < _req_gate : _ptr_gate - _ptr_y < _req_y) return false;
    return true;
}
extern "C" bool launch_checked_hc_gate_mix_dec2d_bf16_h2560_th512_db1_c40(int32_t N, void* x, uint64_t x_bytes, void* gate, uint64_t gate_bytes, void* y, uint64_t y_bytes, uint32_t block_dim, void* stream) {
    if (!check_launch_hc_gate_mix_dec2d_bf16_h2560_th512_db1_c40(N, x, x_bytes, gate, gate_bytes, y, y_bytes, block_dim, stream)) return false;
    hc_gate_mix_dec2d_bf16_h2560_th512_db1_c40<<<block_dim, nullptr, stream>>>(N, static_cast<uint8_t*>(x), static_cast<uint8_t*>(gate), static_cast<uint8_t*>(y));
    return true;
}
