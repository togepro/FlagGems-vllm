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
// Auto-generated standalone Ascend 910C Bare-CCE kernel for hc_gate_mix (generic_bf16_bf16).
// Target: dav-2201-bare (--cce-aicore-arch=dav-c220-vec), block_dim=48.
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

extern "C" __global__ __vector__ __aicore__ void hc_gate_mix_generic_bf16_bf16_c1024(int32_t N, int32_t H, int32_t HC, int64_t SX, int64_t SG, GM_ADDR x, GM_ADDR gate, GM_ADDR y) {
    using namespace AscendC;
    KERNEL_TASK_TYPE_DEFAULT(KERNEL_TYPE_AIV_ONLY);
#if defined(__CCE_AICORE__) && !defined(__DAV_C220_VEC__) && !(defined(__CCE_AICORE_ENABLE_MIX__) && __CCE_AICORE__ == 220)
#error "Pure-AIV dav-2201-bare kernel 'hc_gate_mix_generic_bf16_bf16_c1024' requires --cce-aicore-arch=dav-c220-vec (or --npu-arch=dav-2201)"
#endif
    if ASCEND_IS_AIV {
        set_mask_norm();
        const int32_t block = GetBlockIdx();
        const int32_t sub = 0;
        const int32_t group = block;
        const int32_t rank = 0;
        // AIV:0 Bind on S
        float inv_hc = (1.0f / static_cast<float>(HC));
        // AIV:1 Vector/fill on V
        {
            __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 2048 + 0));
            set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
            vector_dup(reinterpret_cast<__ubuf__ uint16_t*>(_dst + (0)), static_cast<uint16_t>(0x0000u), 8, 1, 1, 8, 8);
        }
        // AIV:2 Vector/fill on V
        {
            __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 2048 + 0));
            vector_dup(reinterpret_cast<__ubuf__ uint16_t*>(_dst + (0)), static_cast<uint16_t>(0x0000u), 8, 1, 1, 8, 8);
        }
        // AIV:3 Vector/fill on V
        {
            __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(68096 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
            set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
            vector_dup(_dst + (0), static_cast<float>(0.0f), 16, 1, 1, 8, 8);
        }
        // AIV:4 Vector/fill on V
        {
            __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
            vector_dup(_dst + (0), static_cast<float>(0.0f), 16, 1, 1, 8, 8);
        }
        // AIV:5 Vector/fill on V
        {
            __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(135424 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
            vector_dup(_dst + (0), static_cast<float>(0.0f), 16, 1, 1, 8, 8);
        }
        // AIV:6 Vector/fill on V
        {
            __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(2560 + static_cast<int64_t>(static_cast<int32_t>(0)) * 2048 + 0));
            set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
            vector_dup(reinterpret_cast<__ubuf__ uint16_t*>(_dst + (0)), static_cast<uint16_t>(0x0000u), 8, 1, 1, 8, 8);
        }
        // AIV:7 SetFlag on V
        {
            set_flag(PIPE_V, PIPE_MTE2, EVENT_ID1);
        }
        // AIV:8 WaitFlag on MTE2
        {
            wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID1);
        }
        const int32_t _stop_0 = (N * floor_div((H + static_cast<int32_t>(1023)), static_cast<int32_t>(1024)));
        const int32_t _step_0 = static_cast<int32_t>(48);
        for (int32_t t = block; (_step_0 > 0 ? t < _stop_0 : t > _stop_0); t += _step_0) {
            // AIV:9.0 Bind on S
            int32_t cur_h = scalar_min(scalar_max((H - (floor_mod(t, floor_div((H + static_cast<int32_t>(1023)), static_cast<int32_t>(1024))) * static_cast<int32_t>(1024))), static_cast<int32_t>(1)), static_cast<int32_t>(1024));
            // AIV:9.1 Vector/fill on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(5120 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                vector_dup(_dst + (0), static_cast<float>(0.0f), 16, 1, 1, 8, 8);
            }
            // AIV:9.2 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            const int32_t _stop_1 = HC;
            const int32_t _step_1 = static_cast<int32_t>(1);
            for (int32_t c = static_cast<int32_t>(0); (_step_1 > 0 ? c < _stop_1 : c > _stop_1); c += _step_1) {
                // AIV:9.3.0 GM->UB/pad on MTE2
                {
                    bfloat16_t _pv = static_cast<bfloat16_t>(0.0f);
                    uint16_t _pvb = 0u;
                    __builtin_memcpy(&_pvb, &_pv, 2);
                    set_mov_pad_val(static_cast<uint64_t>(_pvb));
                    copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 2048 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(x + (((static_cast<int64_t>((((static_cast<int64_t>(floor_div(t, floor_div((H + static_cast<int32_t>(1023)), static_cast<int32_t>(1024)))) * SX) + static_cast<int64_t>((floor_mod(t, floor_div((H + static_cast<int32_t>(1023)), static_cast<int32_t>(1024))) * static_cast<int32_t>(1024)))) + (static_cast<int64_t>(c) * static_cast<int64_t>(H)))) * 1)) * 16 / 8)), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(cur_h) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>((((32u - (static_cast<uint32_t>((static_cast<int64_t>(cur_h) * 2)) & 31u)) & 31u) / 2u)), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                }
                // AIV:9.3.1 GM->UB/pad on MTE2
                {
                    bfloat16_t _pv = static_cast<bfloat16_t>(0.0f);
                    uint16_t _pvb = 0u;
                    __builtin_memcpy(&_pvb, &_pv, 2);
                    set_mov_pad_val(static_cast<uint64_t>(_pvb));
                    copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 2048 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(gate + (((static_cast<int64_t>((((static_cast<int64_t>(floor_div(t, floor_div((H + static_cast<int32_t>(1023)), static_cast<int32_t>(1024)))) * SG) + static_cast<int64_t>((floor_mod(t, floor_div((H + static_cast<int32_t>(1023)), static_cast<int32_t>(1024))) * static_cast<int32_t>(1024)))) + (static_cast<int64_t>(c) * static_cast<int64_t>(H)))) * 1)) * 16 / 8)), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(cur_h) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>((((32u - (static_cast<uint32_t>((static_cast<int64_t>(cur_h) * 2)) & 31u)) & 31u) / 2u)), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                }
                // AIV:9.3.2 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:9.3.3 WaitFlag on V
                {
                    wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:9.3.4 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(68096 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 2048 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(cur_h);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vconv_bf162f32(_dst, _src, 1, 1, 1, 8, 4);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:9.3.5 Vector/cast on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 2048 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(cur_h);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vconv_bf162f32(_dst, _src, 1, 1, 1, 8, 4);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:9.3.6 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:9.3.7 Vector/mul on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(135424 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(cur_h);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vmuls(_dst, _src, static_cast<float>(-1.0f), 1, 1, 1, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:9.3.8 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:9.3.9 Vector/exp on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(135424 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(cur_h);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vexp(_dst, _src, 1, 1, 1, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:9.3.10 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:9.3.11 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(135424 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(cur_h);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vadds(_dst, _src, static_cast<float>(1.0f), 1, 1, 1, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:9.3.12 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:9.3.13 Vector/div on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(68096 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(135424 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(cur_h);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vdiv(_dst, _s0, _s1, 1, 1, 1, 1, 8, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:9.3.14 Barrier on V
                {
                    pipe_barrier(PIPE_V);
                }
                // AIV:9.3.15 Vector/add on V
                {
                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(5120 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(5120 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                    const uint64_t _cnt = static_cast<uint64_t>(cur_h);
                    if (_cnt > 0ULL) {
                        set_mask_count();
                        set_vector_mask(0x0ULL, _cnt);
                        vadd(_dst, _s0, _s1, 1, 1, 1, 1, 8, 8, 8);
                        set_mask_norm();
                        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                    }
                }
                // AIV:9.3.16 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
                }
                // AIV:9.3.17 WaitFlag on MTE2
                {
                    wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
                }
            }
            // AIV:9.4 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:9.5 Vector/mul on V
            {
                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(68096 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(5120 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                const uint64_t _cnt = static_cast<uint64_t>(cur_h);
                if (_cnt > 0ULL) {
                    set_mask_count();
                    set_vector_mask(0x0ULL, _cnt);
                    vmuls(_dst, _src, static_cast<float>(inv_hc), 1, 1, 1, 8, 8);
                    set_mask_norm();
                    set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                }
            }
            // AIV:9.6 Barrier on V
            {
                pipe_barrier(PIPE_V);
            }
            // AIV:9.7 Vector/cast on V
            {
                __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(2560 + static_cast<int64_t>(static_cast<int32_t>(0)) * 2048 + 0));
                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(68096 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0));
                const uint64_t _cnt = static_cast<uint64_t>(cur_h);
                if (_cnt > 0ULL) {
                    set_mask_count();
                    set_vector_mask(0x0ULL, _cnt);
                    vconv_f322bf16r(_dst, _src, 1, 1, 1, 4, 8);
                    set_mask_norm();
                    set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                }
            }
            // AIV:9.8 SetFlag on V
            {
                set_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
            }
            // AIV:9.9 WaitFlag on MTE3
            {
                wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
            }
            // AIV:9.10 UB->GM/pad on MTE3
            {
                copy_ubuf_to_gm_align_b16(reinterpret_cast<__gm__ bfloat16_t*>(y + (((static_cast<int64_t>(floor_div(t, floor_div((H + static_cast<int32_t>(1023)), static_cast<int32_t>(1024)))) * static_cast<int64_t>(H)) + (static_cast<int64_t>((floor_mod(t, floor_div((H + static_cast<int32_t>(1023)), static_cast<int32_t>(1024))) * static_cast<int32_t>(1024))) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(2560 + static_cast<int64_t>(static_cast<int32_t>(0)) * 2048 + 0)), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(cur_h) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
            }
            // AIV:9.11 SetFlag on MTE3
            {
                set_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
            }
            // AIV:9.12 WaitFlag on V
            {
                wait_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
            }
        }
        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
    }
}

extern "C" bool check_hc_gate_mix_generic_bf16_bf16_c1024_scalars(int32_t N, int32_t H, int32_t HC, int64_t SX, int64_t SG) {
    return N >= static_cast<int32_t>(1) && N <= static_cast<int32_t>(16384) && H >= static_cast<int32_t>(1) && H <= static_cast<int32_t>(16384) && HC >= static_cast<int32_t>(1) && HC <= static_cast<int32_t>(32) && SX >= static_cast<int64_t>(0LL) && SX <= static_cast<int64_t>(262144LL) && SG >= static_cast<int64_t>(0LL) && SG <= static_cast<int64_t>(262144LL) && static_cast<int64_t>(H) >= static_cast<int64_t>(H) * static_cast<int64_t>(static_cast<int32_t>(1));
}

extern "C" void launch_hc_gate_mix_generic_bf16_bf16_c1024(int32_t N, int32_t H, int32_t HC, int64_t SX, int64_t SG, void* x, void* gate, void* y, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return;
    if (!check_hc_gate_mix_generic_bf16_bf16_c1024_scalars(N, H, HC, SX, SG)) return;
    hc_gate_mix_generic_bf16_bf16_c1024<<<block_dim, nullptr, stream>>>(N, H, HC, SX, SG, static_cast<uint8_t*>(x), static_cast<uint8_t*>(gate), static_cast<uint8_t*>(y));
}

extern "C" bool check_launch_hc_gate_mix_generic_bf16_bf16_c1024(int32_t N, int32_t H, int32_t HC, int64_t SX, int64_t SG, void* x, uint64_t x_bytes, void* gate, uint64_t gate_bytes, void* y, uint64_t y_bytes, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return false;
    if (!check_hc_gate_mix_generic_bf16_bf16_c1024_scalars(N, H, HC, SX, SG)) return false;
    uint64_t _req_x = ((static_cast<uint64_t>((((static_cast<int64_t>(N) - static_cast<int32_t>(1)) * SX) + (static_cast<int64_t>(HC) * static_cast<int64_t>(H)))) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>((((static_cast<int64_t>(N) - static_cast<int32_t>(1)) * SX) + (static_cast<int64_t>(HC) * static_cast<int64_t>(H)))) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_x = reinterpret_cast<uintptr_t>(x);
    if (!_ptr_x || _ptr_x % 32 || x_bytes < _req_x || _req_x > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_x < x_bytes) return false;
    uint64_t _req_gate = ((static_cast<uint64_t>((((static_cast<int64_t>(N) - static_cast<int32_t>(1)) * SG) + (static_cast<int64_t>(HC) * static_cast<int64_t>(H)))) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>((((static_cast<int64_t>(N) - static_cast<int32_t>(1)) * SG) + (static_cast<int64_t>(HC) * static_cast<int64_t>(H)))) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_gate = reinterpret_cast<uintptr_t>(gate);
    if (!_ptr_gate || _ptr_gate % 32 || gate_bytes < _req_gate || _req_gate > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_gate < gate_bytes) return false;
    uint64_t _req_y = ((static_cast<uint64_t>(N) == 0 || static_cast<uint64_t>(H) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(N) - 1ULL) * static_cast<uint64_t>(H) + (static_cast<uint64_t>(H) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_y = reinterpret_cast<uintptr_t>(y);
    if (!_ptr_y || _ptr_y % 32 || y_bytes < _req_y || _req_y > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_y < y_bytes) return false;
    if (_ptr_x <= _ptr_y ? _ptr_y - _ptr_x < _req_x : _ptr_x - _ptr_y < _req_y) return false;
    if (_ptr_gate <= _ptr_y ? _ptr_y - _ptr_gate < _req_gate : _ptr_gate - _ptr_y < _req_y) return false;
    return true;
}
extern "C" bool launch_checked_hc_gate_mix_generic_bf16_bf16_c1024(int32_t N, int32_t H, int32_t HC, int64_t SX, int64_t SG, void* x, uint64_t x_bytes, void* gate, uint64_t gate_bytes, void* y, uint64_t y_bytes, uint32_t block_dim, void* stream) {
    if (!check_launch_hc_gate_mix_generic_bf16_bf16_c1024(N, H, HC, SX, SG, x, x_bytes, gate, gate_bytes, y, y_bytes, block_dim, stream)) return false;
    hc_gate_mix_generic_bf16_bf16_c1024<<<block_dim, nullptr, stream>>>(N, H, HC, SX, SG, static_cast<uint8_t*>(x), static_cast<uint8_t*>(gate), static_cast<uint8_t*>(y));
    return true;
}
