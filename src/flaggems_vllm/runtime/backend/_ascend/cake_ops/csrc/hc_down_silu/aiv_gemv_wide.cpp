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
// Auto-generated standalone Ascend 910C Bare-CCE kernel for hc_down_silu (aiv_gemv_wide).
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

extern "C" __global__ __vector__ __aicore__ void hc_down_silu_aiv_gemv_bk512_m5_c7_wide(int32_t M, int32_t K, int32_t N, int32_t RANK, int32_t WIDTH, int64_t SX, int64_t SW, int32_t HC, GM_ADDR X, GM_ADDR W, GM_ADDR O) {
    using namespace AscendC;
    KERNEL_TASK_TYPE_DEFAULT(KERNEL_TYPE_AIV_ONLY);
#if defined(__CCE_AICORE__) && !defined(__DAV_C220_VEC__) && !(defined(__CCE_AICORE_ENABLE_MIX__) && __CCE_AICORE__ == 220)
#error "Pure-AIV dav-2201-bare kernel 'hc_down_silu_aiv_gemv_bk512_m5_c7_wide' requires --cce-aicore-arch=dav-c220-vec (or --npu-arch=dav-2201)"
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
        int32_t c_begin = ((block * floor_div(WIDTH, static_cast<int32_t>(48))) + scalar_min(block, floor_mod(WIDTH, static_cast<int32_t>(48))));
        // AIV:2 Bind on S
        int32_t c_total = (floor_div(WIDTH, static_cast<int32_t>(48)) + static_cast<int32_t>((block < floor_mod(WIDTH, static_cast<int32_t>(48)))));
        // AIV:3 Bind on S
        int32_t c_end_all = (c_begin + c_total);
        // AIV:4 Bind on S
        int32_t k_full = floor_div(K, static_cast<int32_t>(512));
        // AIV:5 Bind on S
        int32_t k_rem = floor_mod(K, static_cast<int32_t>(512));
        if ((c_total > static_cast<int32_t>(0))) {
            // AIV:6.yes.0 Bind on S
            int32_t p0_lo = c_begin;
            // AIV:6.yes.1 Bind on S
            int32_t p0_hi = scalar_min(c_end_all, RANK);
            if ((p0_lo < p0_hi)) {
                // AIV:6.yes.2.yes.0 Bind on S
                int32_t p0_cnt = (p0_hi - p0_lo);
                // AIV:6.yes.2.yes.1 Bind on S
                int32_t p0_cchunks = floor_div(((p0_cnt + static_cast<int32_t>(7)) - static_cast<int32_t>(1)), static_cast<int32_t>(7));
                // AIV:6.yes.2.yes.2 Bind on S
                int32_t p0_mchunks = floor_div(((M + static_cast<int32_t>(5)) - static_cast<int32_t>(1)), static_cast<int32_t>(5));
                const int32_t _stop_0 = p0_cchunks;
                const int32_t _step_0 = static_cast<int32_t>(1);
                for (int32_t cc_0 = static_cast<int32_t>(0); (_step_0 > 0 ? cc_0 < _stop_0 : cc_0 > _stop_0); cc_0 += _step_0) {
                    // AIV:6.yes.2.yes.3.0 Bind on S
                    int32_t c0_0 = (p0_lo + (cc_0 * static_cast<int32_t>(7)));
                    // AIV:6.yes.2.yes.3.1 Bind on S
                    int32_t cact_0 = scalar_min(static_cast<int32_t>(7), (p0_hi - c0_0));
                    const int32_t _stop_1 = p0_mchunks;
                    const int32_t _step_1 = static_cast<int32_t>(1);
                    for (int32_t mc_0 = static_cast<int32_t>(0); (_step_1 > 0 ? mc_0 < _stop_1 : mc_0 > _stop_1); mc_0 += _step_1) {
                        // AIV:6.yes.2.yes.3.2.0 Bind on S
                        int32_t m0_0 = (mc_0 * static_cast<int32_t>(5));
                        // AIV:6.yes.2.yes.3.2.1 Bind on S
                        int32_t mact_0 = scalar_min(static_cast<int32_t>(5), (M - m0_0));
                        // AIV:6.yes.2.yes.3.2.2 Bind on S
                        int32_t tseq_0 = ((cc_0 * p0_mchunks) + mc_0);
                        // AIV:6.yes.2.yes.3.2.3 Vector/fill on V
                        {
                            __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 71680 + 0));
                            set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                            for (uint32_t _vr = 0; _vr < 1u; ++_vr) {
                                vector_dup(_dst + (_vr * 16320u + 0), static_cast<float>(0.0f), 255, 1, 1, 8, 8);
                            }
                            vector_dup(_dst + (16320), static_cast<float>(0.0f), 25, 1, 1, 8, 8);
                        }
                        // AIV:6.yes.2.yes.3.2.4 Barrier on V
                        {
                            pipe_barrier(PIPE_V);
                        }
                        // AIV:6.yes.2.yes.3.2.5 Bind on S
                        int32_t kf_0_trips = scalar_max(static_cast<int32_t>(0), k_full);
                        // AIV:6.yes.2.yes.3.2.6 SetFlag on MTE2
                        {
                            set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                        }
                        const int32_t _stop_2 = kf_0_trips;
                        const int32_t _step_2 = static_cast<int32_t>(1);
                        for (int32_t kf_0 = static_cast<int32_t>(0); (_step_2 > 0 ? kf_0 < _stop_2 : kf_0 > _stop_2); kf_0 += _step_2) {
                            if ((kf_0 == static_cast<int32_t>(0))) {
                                const int32_t _stop_3 = mact_0;
                                const int32_t _step_3 = static_cast<int32_t>(1);
                                for (int32_t lm_0 = static_cast<int32_t>(0); (_step_3 > 0 ? lm_0 < _stop_3 : lm_0 > _stop_3); lm_0 += _step_3) {
                                    // AIV:6.yes.2.yes.3.2.7.0.yes.0.0 GM->UB/pad on MTE2
                                    {
                                        copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + ((static_cast<int64_t>(lm_0) * 512)) * 16 / 8)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>((m0_0 + lm_0)) * SX) + (static_cast<int64_t>(kf_0) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, static_cast<uint16_t>(1), static_cast<uint32_t>(1024), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                                    }
                                }
                                const int32_t _stop_4 = cact_0;
                                const int32_t _step_4 = static_cast<int32_t>(1);
                                for (int32_t lc_0 = static_cast<int32_t>(0); (_step_4 > 0 ? lc_0 < _stop_4 : lc_0 > _stop_4); lc_0 += _step_4) {
                                    // AIV:6.yes.2.yes.3.2.7.0.yes.1.0 GM->UB/pad on MTE2
                                    {
                                        copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>(0)) * 7168 + ((static_cast<int64_t>(lc_0) * 512)) * 16 / 8)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>((c0_0 + lc_0)) * SW) + (static_cast<int64_t>(kf_0) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, static_cast<uint16_t>(1), static_cast<uint32_t>(1024), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                                    }
                                }
                                // AIV:6.yes.2.yes.3.2.7.0.yes.2 SetFlag on MTE2
                                {
                                    set_flag(PIPE_MTE2, PIPE_V, EVENT_ID1);
                                }
                                // AIV:6.yes.2.yes.3.2.7.0.yes.3 WaitFlag on V
                                {
                                    wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID1);
                                }
                            }
                            // AIV:6.yes.2.yes.3.2.7.1 WaitFlag on V
                            {
                                wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                            }
                            // AIV:6.yes.2.yes.3.2.7.2 SetFlag on V
                            {
                                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
                            }
                            // AIV:6.yes.2.yes.3.2.7.3 WaitFlag on MTE2
                            {
                                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
                            }
                            if (((kf_0 + static_cast<int32_t>(1)) < kf_0_trips)) {
                                const int32_t _stop_5 = mact_0;
                                const int32_t _step_5 = static_cast<int32_t>(1);
                                for (int32_t lm_0 = static_cast<int32_t>(0); (_step_5 > 0 ? lm_0 < _stop_5 : lm_0 > _stop_5); lm_0 += _step_5) {
                                    // AIV:6.yes.2.yes.3.2.7.4.yes.0.0 GM->UB/pad on MTE2
                                    {
                                        copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>((static_cast<int32_t>((kf_0 & static_cast<int32_t>(1))) ^ static_cast<int32_t>(1)))) * 5120 + ((static_cast<int64_t>(lm_0) * 512)) * 16 / 8)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>((m0_0 + lm_0)) * SX) + (static_cast<int64_t>((kf_0 + static_cast<int32_t>(1))) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, static_cast<uint16_t>(1), static_cast<uint32_t>(1024), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                                    }
                                }
                                const int32_t _stop_6 = cact_0;
                                const int32_t _step_6 = static_cast<int32_t>(1);
                                for (int32_t lc_0 = static_cast<int32_t>(0); (_step_6 > 0 ? lc_0 < _stop_6 : lc_0 > _stop_6); lc_0 += _step_6) {
                                    // AIV:6.yes.2.yes.3.2.7.4.yes.1.0 GM->UB/pad on MTE2
                                    {
                                        copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>((static_cast<int32_t>((kf_0 & static_cast<int32_t>(1))) ^ static_cast<int32_t>(1)))) * 7168 + ((static_cast<int64_t>(lc_0) * 512)) * 16 / 8)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>((c0_0 + lc_0)) * SW) + (static_cast<int64_t>((kf_0 + static_cast<int32_t>(1))) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, static_cast<uint16_t>(1), static_cast<uint32_t>(1024), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                                    }
                                }
                            }
                            // AIV:6.yes.2.yes.3.2.7.5 SetFlag on MTE2
                            {
                                set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                            }
                            const int32_t _stop_7 = mact_0;
                            const int32_t _step_7 = static_cast<int32_t>(1);
                            for (int32_t cx_0 = static_cast<int32_t>(0); (_step_7 > 0 ? cx_0 < _stop_7 : cx_0 > _stop_7); cx_0 += _step_7) {
                                // AIV:6.yes.2.yes.3.2.7.6.0 Vector/cast on V
                                {
                                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(137216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + ((static_cast<int64_t>(cx_0) * 512)) * 32 / 8));
                                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>((kf_0 & static_cast<int32_t>(1)))) * 5120 + ((static_cast<int64_t>(cx_0) * 512)) * 16 / 8));
                                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                                    vconv_bf162f32(_dst + (0), _src + (0), 8, 1, 1, 8, 4);
                                }
                            }
                            const int32_t _stop_8 = cact_0;
                            const int32_t _step_8 = static_cast<int32_t>(1);
                            for (int32_t cw_0 = static_cast<int32_t>(0); (_step_8 > 0 ? cw_0 < _stop_8 : cw_0 > _stop_8); cw_0 += _step_8) {
                                // AIV:6.yes.2.yes.3.2.7.7.0 Vector/cast on V
                                {
                                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(24576 + static_cast<int64_t>(static_cast<int32_t>(0)) * 14336 + ((static_cast<int64_t>(cw_0) * 512)) * 32 / 8));
                                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>((kf_0 & static_cast<int32_t>(1)))) * 7168 + ((static_cast<int64_t>(cw_0) * 512)) * 16 / 8));
                                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                                    vconv_bf162f32(_dst + (0), _src + (0), 8, 1, 1, 8, 4);
                                }
                            }
                            // AIV:6.yes.2.yes.3.2.7.8 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            const int32_t _stop_9 = mact_0;
                            const int32_t _step_9 = static_cast<int32_t>(1);
                            for (int32_t am_0 = static_cast<int32_t>(0); (_step_9 > 0 ? am_0 < _stop_9 : am_0 > _stop_9); am_0 += _step_9) {
                                const int32_t _stop_10 = cact_0;
                                const int32_t _step_10 = static_cast<int32_t>(1);
                                for (int32_t ac_0 = static_cast<int32_t>(0); (_step_10 > 0 ? ac_0 < _stop_10 : ac_0 > _stop_10); ac_0 += _step_10) {
                                    // AIV:6.yes.2.yes.3.2.7.9.0.0 Vector/mla on V
                                    {
                                        __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 71680 + ((static_cast<int64_t>(am_0) * 3584) + (static_cast<int64_t>(ac_0) * 512)) * 32 / 8));
                                        __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(24576 + static_cast<int64_t>(static_cast<int32_t>(0)) * 14336 + ((static_cast<int64_t>(ac_0) * 512)) * 32 / 8));
                                        __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(137216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + ((static_cast<int64_t>(am_0) * 512)) * 32 / 8));
                                        set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                                        vmla(_dst + (0), _s0 + (0), _s1 + (0), 8, 1, 1, 1, 8, 8, 8);
                                    }
                                }
                            }
                            // AIV:6.yes.2.yes.3.2.7.10 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                        }
                        // AIV:6.yes.2.yes.3.2.8 WaitFlag on V
                        {
                            wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                        }
                        // AIV:6.yes.2.yes.3.2.9 SetFlag on V
                        {
                            set_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
                        }
                        // AIV:6.yes.2.yes.3.2.10 WaitFlag on MTE2
                        {
                            wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
                        }
                        if ((k_rem > static_cast<int32_t>(0))) {
                            // AIV:6.yes.2.yes.3.2.11.yes.0 Vector/fill on V
                            {
                                __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                                set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                                vector_dup(reinterpret_cast<__ubuf__ uint16_t*>(_dst + (0)), static_cast<uint16_t>(0x0000u), 20, 1, 1, 8, 8);
                            }
                            // AIV:6.yes.2.yes.3.2.11.yes.1 Vector/fill on V
                            {
                                __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>(0)) * 7168 + 0));
                                vector_dup(reinterpret_cast<__ubuf__ uint16_t*>(_dst + (0)), static_cast<uint16_t>(0x0000u), 28, 1, 1, 8, 8);
                            }
                            // AIV:6.yes.2.yes.3.2.11.yes.2 SetFlag on V
                            {
                                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID2);
                            }
                            // AIV:6.yes.2.yes.3.2.11.yes.3 WaitFlag on MTE2
                            {
                                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID2);
                            }
                            const int32_t _stop_11 = mact_0;
                            const int32_t _step_11 = static_cast<int32_t>(1);
                            for (int32_t ltm_0 = static_cast<int32_t>(0); (_step_11 > 0 ? ltm_0 < _stop_11 : ltm_0 > _stop_11); ltm_0 += _step_11) {
                                // AIV:6.yes.2.yes.3.2.11.yes.4.0 GM->UB/pad on MTE2
                                {
                                    bfloat16_t _pv = static_cast<bfloat16_t>(0.0f);
                                    uint16_t _pvb = 0u;
                                    __builtin_memcpy(&_pvb, &_pv, 2);
                                    set_mov_pad_val(static_cast<uint64_t>(_pvb));
                                    copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + ((static_cast<int64_t>(ltm_0) * 512)) * 16 / 8)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>((m0_0 + ltm_0)) * SX) + (static_cast<int64_t>(k_full) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(k_rem) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>((((32u - (static_cast<uint32_t>((static_cast<int64_t>(k_rem) * 2)) & 31u)) & 31u) / 2u)), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                                }
                            }
                            const int32_t _stop_12 = cact_0;
                            const int32_t _step_12 = static_cast<int32_t>(1);
                            for (int32_t ltc_0 = static_cast<int32_t>(0); (_step_12 > 0 ? ltc_0 < _stop_12 : ltc_0 > _stop_12); ltc_0 += _step_12) {
                                // AIV:6.yes.2.yes.3.2.11.yes.5.0 GM->UB/pad on MTE2
                                {
                                    bfloat16_t _pv = static_cast<bfloat16_t>(0.0f);
                                    uint16_t _pvb = 0u;
                                    __builtin_memcpy(&_pvb, &_pv, 2);
                                    set_mov_pad_val(static_cast<uint64_t>(_pvb));
                                    copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>(0)) * 7168 + ((static_cast<int64_t>(ltc_0) * 512)) * 16 / 8)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>((c0_0 + ltc_0)) * SW) + (static_cast<int64_t>(k_full) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(k_rem) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>((((32u - (static_cast<uint32_t>((static_cast<int64_t>(k_rem) * 2)) & 31u)) & 31u) / 2u)), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                                }
                            }
                            // AIV:6.yes.2.yes.3.2.11.yes.6 SetFlag on MTE2
                            {
                                set_flag(PIPE_MTE2, PIPE_V, EVENT_ID2);
                            }
                            // AIV:6.yes.2.yes.3.2.11.yes.7 WaitFlag on V
                            {
                                wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID2);
                            }
                            const int32_t _stop_13 = mact_0;
                            const int32_t _step_13 = static_cast<int32_t>(1);
                            for (int32_t cx_0 = static_cast<int32_t>(0); (_step_13 > 0 ? cx_0 < _stop_13 : cx_0 > _stop_13); cx_0 += _step_13) {
                                // AIV:6.yes.2.yes.3.2.11.yes.8.0 Vector/cast on V
                                {
                                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(137216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + ((static_cast<int64_t>(cx_0) * 512)) * 32 / 8));
                                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + ((static_cast<int64_t>(cx_0) * 512)) * 16 / 8));
                                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                                    vconv_bf162f32(_dst + (0), _src + (0), 8, 1, 1, 8, 4);
                                }
                            }
                            const int32_t _stop_14 = cact_0;
                            const int32_t _step_14 = static_cast<int32_t>(1);
                            for (int32_t cw_0 = static_cast<int32_t>(0); (_step_14 > 0 ? cw_0 < _stop_14 : cw_0 > _stop_14); cw_0 += _step_14) {
                                // AIV:6.yes.2.yes.3.2.11.yes.9.0 Vector/cast on V
                                {
                                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(24576 + static_cast<int64_t>(static_cast<int32_t>(0)) * 14336 + ((static_cast<int64_t>(cw_0) * 512)) * 32 / 8));
                                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>(0)) * 7168 + ((static_cast<int64_t>(cw_0) * 512)) * 16 / 8));
                                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                                    vconv_bf162f32(_dst + (0), _src + (0), 8, 1, 1, 8, 4);
                                }
                            }
                            // AIV:6.yes.2.yes.3.2.11.yes.10 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            const int32_t _stop_15 = mact_0;
                            const int32_t _step_15 = static_cast<int32_t>(1);
                            for (int32_t am_0 = static_cast<int32_t>(0); (_step_15 > 0 ? am_0 < _stop_15 : am_0 > _stop_15); am_0 += _step_15) {
                                const int32_t _stop_16 = cact_0;
                                const int32_t _step_16 = static_cast<int32_t>(1);
                                for (int32_t ac_0 = static_cast<int32_t>(0); (_step_16 > 0 ? ac_0 < _stop_16 : ac_0 > _stop_16); ac_0 += _step_16) {
                                    // AIV:6.yes.2.yes.3.2.11.yes.11.0.0 Vector/mla on V
                                    {
                                        __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 71680 + ((static_cast<int64_t>(am_0) * 3584) + (static_cast<int64_t>(ac_0) * 512)) * 32 / 8));
                                        __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(24576 + static_cast<int64_t>(static_cast<int32_t>(0)) * 14336 + ((static_cast<int64_t>(ac_0) * 512)) * 32 / 8));
                                        __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(137216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + ((static_cast<int64_t>(am_0) * 512)) * 32 / 8));
                                        set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                                        vmla(_dst + (0), _s0 + (0), _s1 + (0), 8, 1, 1, 1, 8, 8, 8);
                                    }
                                }
                            }
                            // AIV:6.yes.2.yes.3.2.11.yes.12 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            // AIV:6.yes.2.yes.3.2.11.yes.13 SetFlag on V
                            {
                                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID2);
                            }
                            // AIV:6.yes.2.yes.3.2.11.yes.14 WaitFlag on MTE2
                            {
                                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID2);
                            }
                        }
                        const int32_t _stop_17 = mact_0;
                        const int32_t _step_17 = static_cast<int32_t>(1);
                        for (int32_t em_0 = static_cast<int32_t>(0); (_step_17 > 0 ? em_0 < _stop_17 : em_0 > _stop_17); em_0 += _step_17) {
                            // AIV:6.yes.2.yes.3.2.12.0 Reduce/sum on V
                            {
                                auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 71680 + static_cast<int64_t>((em_0 * static_cast<int32_t>(14336)))));
                                auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(38912 + static_cast<int64_t>(static_cast<int32_t>(0)) * 224 + static_cast<int64_t>(static_cast<int32_t>(0))));
                                set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                                vcadd(_gr_dst + 0, _gr_src + 0, 56, 1, 1, 8, 0);
                            }
                            // AIV:6.yes.2.yes.3.2.12.1 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            // AIV:6.yes.2.yes.3.2.12.2 Reduce/sum on V
                            {
                                auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(38912 + static_cast<int64_t>(static_cast<int32_t>(0)) * 224 + 0));
                                auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(39168 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                set_vector_mask(0x0ULL, 0xFFULL);
                                vcadd(_gr_dst + 0, _gr_src + 0, 7, 1, 1, 1, 0);
                            }
                            // AIV:6.yes.2.yes.3.2.12.3 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            // AIV:6.yes.2.yes.3.2.12.4 Vector/cast on V
                            {
                                __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(39424 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(39168 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                set_vector_mask(0x0ULL, 0x7FULL);
                                vconv_f322bf16r(_dst + (0), _src + (0), 1, 1, 1, 4, 8);
                            }
                            // AIV:6.yes.2.yes.3.2.12.5 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            // AIV:6.yes.2.yes.3.2.12.6 Vector/cast on V
                            {
                                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(39680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(39424 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                vconv_bf162f32(_dst + (0), _src + (0), 1, 1, 1, 8, 4);
                            }
                            // AIV:6.yes.2.yes.3.2.12.7 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            // AIV:6.yes.2.yes.3.2.12.8 Vector/mul on V
                            {
                                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(39936 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(39680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                vmuls(_dst + (0), _src + (0), static_cast<float>(inv_hc), 1, 1, 1, 8, 8);
                            }
                            // AIV:6.yes.2.yes.3.2.12.9 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            // AIV:6.yes.2.yes.3.2.12.10 Vector/neg on V
                            {
                                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40192 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(39936 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                vmuls(_dst + (0), _src + (0), static_cast<float>(-1.0f), 1, 1, 1, 8, 8);
                            }
                            // AIV:6.yes.2.yes.3.2.12.11 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            // AIV:6.yes.2.yes.3.2.12.12 Vector/exp on V
                            {
                                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40192 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40192 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                vexp(_dst + (0), _src + (0), 1, 1, 1, 8, 8);
                            }
                            // AIV:6.yes.2.yes.3.2.12.13 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            // AIV:6.yes.2.yes.3.2.12.14 Vector/add on V
                            {
                                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40192 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40192 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 1, 1, 1, 8, 8);
                            }
                            // AIV:6.yes.2.yes.3.2.12.15 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            // AIV:6.yes.2.yes.3.2.12.16 Vector/div on V
                            {
                                __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40448 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(39936 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40192 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                vdiv(_dst + (0), _s0 + (0), _s1 + (0), 1, 1, 1, 1, 8, 8, 8);
                            }
                            // AIV:6.yes.2.yes.3.2.12.17 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            // AIV:6.yes.2.yes.3.2.12.18 Vector/cast on V
                            {
                                __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40704 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(40448 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                vconv_f322bf16r(_dst + (0), _src + (0), 1, 1, 1, 4, 8);
                            }
                            // AIV:6.yes.2.yes.3.2.12.19 SetFlag on V
                            {
                                set_flag(PIPE_V, PIPE_MTE3, EVENT_ID3);
                            }
                            // AIV:6.yes.2.yes.3.2.12.20 WaitFlag on MTE3
                            {
                                wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID3);
                            }
                            // AIV:6.yes.2.yes.3.2.12.21 UB->GM/pad on MTE3
                            {
                                copy_ubuf_to_gm_align_b16(reinterpret_cast<__gm__ bfloat16_t*>(O + (static_cast<int64_t>((((static_cast<int64_t>((m0_0 + em_0)) * static_cast<int64_t>(N)) + static_cast<int64_t>(c0_0)) * static_cast<int32_t>(2))))), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(40704 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0)), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(cact_0) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                            }
                            // AIV:6.yes.2.yes.3.2.12.22 SetFlag on MTE3
                            {
                                set_flag(PIPE_MTE3, PIPE_V, EVENT_ID3);
                            }
                            // AIV:6.yes.2.yes.3.2.12.23 WaitFlag on V
                            {
                                wait_flag(PIPE_MTE3, PIPE_V, EVENT_ID3);
                            }
                        }
                    }
                }
            }
            // AIV:6.yes.3 Bind on S
            int32_t p1_lo = scalar_max(c_begin, RANK);
            // AIV:6.yes.4 Bind on S
            int32_t p1_hi = c_end_all;
            if ((p1_lo < p1_hi)) {
                // AIV:6.yes.5.yes.0 Bind on S
                int32_t p1_cnt = (p1_hi - p1_lo);
                // AIV:6.yes.5.yes.1 Bind on S
                int32_t p1_cchunks = floor_div(((p1_cnt + static_cast<int32_t>(7)) - static_cast<int32_t>(1)), static_cast<int32_t>(7));
                // AIV:6.yes.5.yes.2 Bind on S
                int32_t p1_mchunks = floor_div(((M + static_cast<int32_t>(5)) - static_cast<int32_t>(1)), static_cast<int32_t>(5));
                const int32_t _stop_18 = p1_cchunks;
                const int32_t _step_18 = static_cast<int32_t>(1);
                for (int32_t cc_1 = static_cast<int32_t>(0); (_step_18 > 0 ? cc_1 < _stop_18 : cc_1 > _stop_18); cc_1 += _step_18) {
                    // AIV:6.yes.5.yes.3.0 Bind on S
                    int32_t c0_1 = (p1_lo + (cc_1 * static_cast<int32_t>(7)));
                    // AIV:6.yes.5.yes.3.1 Bind on S
                    int32_t cact_1 = scalar_min(static_cast<int32_t>(7), (p1_hi - c0_1));
                    const int32_t _stop_19 = p1_mchunks;
                    const int32_t _step_19 = static_cast<int32_t>(1);
                    for (int32_t mc_1 = static_cast<int32_t>(0); (_step_19 > 0 ? mc_1 < _stop_19 : mc_1 > _stop_19); mc_1 += _step_19) {
                        // AIV:6.yes.5.yes.3.2.0 Bind on S
                        int32_t m0_1 = (mc_1 * static_cast<int32_t>(5));
                        // AIV:6.yes.5.yes.3.2.1 Bind on S
                        int32_t mact_1 = scalar_min(static_cast<int32_t>(5), (M - m0_1));
                        // AIV:6.yes.5.yes.3.2.2 Bind on S
                        int32_t tseq_1 = ((cc_1 * p1_mchunks) + mc_1);
                        // AIV:6.yes.5.yes.3.2.3 Vector/fill on V
                        {
                            __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 71680 + 0));
                            set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                            for (uint32_t _vr = 0; _vr < 1u; ++_vr) {
                                vector_dup(_dst + (_vr * 16320u + 0), static_cast<float>(0.0f), 255, 1, 1, 8, 8);
                            }
                            vector_dup(_dst + (16320), static_cast<float>(0.0f), 25, 1, 1, 8, 8);
                        }
                        // AIV:6.yes.5.yes.3.2.4 Barrier on V
                        {
                            pipe_barrier(PIPE_V);
                        }
                        // AIV:6.yes.5.yes.3.2.5 Bind on S
                        int32_t kf_1_trips_1 = scalar_max(static_cast<int32_t>(0), k_full);
                        // AIV:6.yes.5.yes.3.2.6 SetFlag on MTE2
                        {
                            set_flag(PIPE_MTE2, PIPE_V, EVENT_ID4);
                        }
                        const int32_t _stop_20 = kf_1_trips_1;
                        const int32_t _step_20 = static_cast<int32_t>(1);
                        for (int32_t kf_1_1 = static_cast<int32_t>(0); (_step_20 > 0 ? kf_1_1 < _stop_20 : kf_1_1 > _stop_20); kf_1_1 += _step_20) {
                            if ((kf_1_1 == static_cast<int32_t>(0))) {
                                const int32_t _stop_21 = mact_1;
                                const int32_t _step_21 = static_cast<int32_t>(1);
                                for (int32_t lm_1 = static_cast<int32_t>(0); (_step_21 > 0 ? lm_1 < _stop_21 : lm_1 > _stop_21); lm_1 += _step_21) {
                                    // AIV:6.yes.5.yes.3.2.7.0.yes.0.0 GM->UB/pad on MTE2
                                    {
                                        copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + ((static_cast<int64_t>(lm_1) * 512)) * 16 / 8)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>((m0_1 + lm_1)) * SX) + (static_cast<int64_t>(kf_1_1) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, static_cast<uint16_t>(1), static_cast<uint32_t>(1024), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                                    }
                                }
                                const int32_t _stop_22 = cact_1;
                                const int32_t _step_22 = static_cast<int32_t>(1);
                                for (int32_t lc_1 = static_cast<int32_t>(0); (_step_22 > 0 ? lc_1 < _stop_22 : lc_1 > _stop_22); lc_1 += _step_22) {
                                    // AIV:6.yes.5.yes.3.2.7.0.yes.1.0 GM->UB/pad on MTE2
                                    {
                                        copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>(0)) * 7168 + ((static_cast<int64_t>(lc_1) * 512)) * 16 / 8)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>((c0_1 + lc_1)) * SW) + (static_cast<int64_t>(kf_1_1) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, static_cast<uint16_t>(1), static_cast<uint32_t>(1024), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                                    }
                                }
                                // AIV:6.yes.5.yes.3.2.7.0.yes.2 SetFlag on MTE2
                                {
                                    set_flag(PIPE_MTE2, PIPE_V, EVENT_ID5);
                                }
                                // AIV:6.yes.5.yes.3.2.7.0.yes.3 WaitFlag on V
                                {
                                    wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID5);
                                }
                            }
                            // AIV:6.yes.5.yes.3.2.7.1 WaitFlag on V
                            {
                                wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID4);
                            }
                            // AIV:6.yes.5.yes.3.2.7.2 SetFlag on V
                            {
                                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID4);
                            }
                            // AIV:6.yes.5.yes.3.2.7.3 WaitFlag on MTE2
                            {
                                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID4);
                            }
                            if (((kf_1_1 + static_cast<int32_t>(1)) < kf_1_trips_1)) {
                                const int32_t _stop_23 = mact_1;
                                const int32_t _step_23 = static_cast<int32_t>(1);
                                for (int32_t lm_1 = static_cast<int32_t>(0); (_step_23 > 0 ? lm_1 < _stop_23 : lm_1 > _stop_23); lm_1 += _step_23) {
                                    // AIV:6.yes.5.yes.3.2.7.4.yes.0.0 GM->UB/pad on MTE2
                                    {
                                        copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>((static_cast<int32_t>((kf_1_1 & static_cast<int32_t>(1))) ^ static_cast<int32_t>(1)))) * 5120 + ((static_cast<int64_t>(lm_1) * 512)) * 16 / 8)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>((m0_1 + lm_1)) * SX) + (static_cast<int64_t>((kf_1_1 + static_cast<int32_t>(1))) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, static_cast<uint16_t>(1), static_cast<uint32_t>(1024), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                                    }
                                }
                                const int32_t _stop_24 = cact_1;
                                const int32_t _step_24 = static_cast<int32_t>(1);
                                for (int32_t lc_1 = static_cast<int32_t>(0); (_step_24 > 0 ? lc_1 < _stop_24 : lc_1 > _stop_24); lc_1 += _step_24) {
                                    // AIV:6.yes.5.yes.3.2.7.4.yes.1.0 GM->UB/pad on MTE2
                                    {
                                        copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>((static_cast<int32_t>((kf_1_1 & static_cast<int32_t>(1))) ^ static_cast<int32_t>(1)))) * 7168 + ((static_cast<int64_t>(lc_1) * 512)) * 16 / 8)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>((c0_1 + lc_1)) * SW) + (static_cast<int64_t>((kf_1_1 + static_cast<int32_t>(1))) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, static_cast<uint16_t>(1), static_cast<uint32_t>(1024), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                                    }
                                }
                            }
                            // AIV:6.yes.5.yes.3.2.7.5 SetFlag on MTE2
                            {
                                set_flag(PIPE_MTE2, PIPE_V, EVENT_ID4);
                            }
                            const int32_t _stop_25 = mact_1;
                            const int32_t _step_25 = static_cast<int32_t>(1);
                            for (int32_t cx_1 = static_cast<int32_t>(0); (_step_25 > 0 ? cx_1 < _stop_25 : cx_1 > _stop_25); cx_1 += _step_25) {
                                // AIV:6.yes.5.yes.3.2.7.6.0 Vector/cast on V
                                {
                                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(137216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + ((static_cast<int64_t>(cx_1) * 512)) * 32 / 8));
                                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>((kf_1_1 & static_cast<int32_t>(1)))) * 5120 + ((static_cast<int64_t>(cx_1) * 512)) * 16 / 8));
                                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                                    vconv_bf162f32(_dst + (0), _src + (0), 8, 1, 1, 8, 4);
                                }
                            }
                            const int32_t _stop_26 = cact_1;
                            const int32_t _step_26 = static_cast<int32_t>(1);
                            for (int32_t cw_1 = static_cast<int32_t>(0); (_step_26 > 0 ? cw_1 < _stop_26 : cw_1 > _stop_26); cw_1 += _step_26) {
                                // AIV:6.yes.5.yes.3.2.7.7.0 Vector/cast on V
                                {
                                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(24576 + static_cast<int64_t>(static_cast<int32_t>(0)) * 14336 + ((static_cast<int64_t>(cw_1) * 512)) * 32 / 8));
                                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>((kf_1_1 & static_cast<int32_t>(1)))) * 7168 + ((static_cast<int64_t>(cw_1) * 512)) * 16 / 8));
                                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                                    vconv_bf162f32(_dst + (0), _src + (0), 8, 1, 1, 8, 4);
                                }
                            }
                            // AIV:6.yes.5.yes.3.2.7.8 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            const int32_t _stop_27 = mact_1;
                            const int32_t _step_27 = static_cast<int32_t>(1);
                            for (int32_t am_1 = static_cast<int32_t>(0); (_step_27 > 0 ? am_1 < _stop_27 : am_1 > _stop_27); am_1 += _step_27) {
                                const int32_t _stop_28 = cact_1;
                                const int32_t _step_28 = static_cast<int32_t>(1);
                                for (int32_t ac_1 = static_cast<int32_t>(0); (_step_28 > 0 ? ac_1 < _stop_28 : ac_1 > _stop_28); ac_1 += _step_28) {
                                    // AIV:6.yes.5.yes.3.2.7.9.0.0 Vector/mla on V
                                    {
                                        __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 71680 + ((static_cast<int64_t>(am_1) * 3584) + (static_cast<int64_t>(ac_1) * 512)) * 32 / 8));
                                        __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(24576 + static_cast<int64_t>(static_cast<int32_t>(0)) * 14336 + ((static_cast<int64_t>(ac_1) * 512)) * 32 / 8));
                                        __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(137216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + ((static_cast<int64_t>(am_1) * 512)) * 32 / 8));
                                        set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                                        vmla(_dst + (0), _s0 + (0), _s1 + (0), 8, 1, 1, 1, 8, 8, 8);
                                    }
                                }
                            }
                            // AIV:6.yes.5.yes.3.2.7.10 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                        }
                        // AIV:6.yes.5.yes.3.2.8 WaitFlag on V
                        {
                            wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID4);
                        }
                        // AIV:6.yes.5.yes.3.2.9 SetFlag on V
                        {
                            set_flag(PIPE_V, PIPE_MTE2, EVENT_ID4);
                        }
                        // AIV:6.yes.5.yes.3.2.10 WaitFlag on MTE2
                        {
                            wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID4);
                        }
                        if ((k_rem > static_cast<int32_t>(0))) {
                            // AIV:6.yes.5.yes.3.2.11.yes.0 Vector/fill on V
                            {
                                __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + 0));
                                set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                                vector_dup(reinterpret_cast<__ubuf__ uint16_t*>(_dst + (0)), static_cast<uint16_t>(0x0000u), 20, 1, 1, 8, 8);
                            }
                            // AIV:6.yes.5.yes.3.2.11.yes.1 Vector/fill on V
                            {
                                __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>(0)) * 7168 + 0));
                                vector_dup(reinterpret_cast<__ubuf__ uint16_t*>(_dst + (0)), static_cast<uint16_t>(0x0000u), 28, 1, 1, 8, 8);
                            }
                            // AIV:6.yes.5.yes.3.2.11.yes.2 SetFlag on V
                            {
                                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID6);
                            }
                            // AIV:6.yes.5.yes.3.2.11.yes.3 WaitFlag on MTE2
                            {
                                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID6);
                            }
                            const int32_t _stop_29 = mact_1;
                            const int32_t _step_29 = static_cast<int32_t>(1);
                            for (int32_t ltm_1 = static_cast<int32_t>(0); (_step_29 > 0 ? ltm_1 < _stop_29 : ltm_1 > _stop_29); ltm_1 += _step_29) {
                                // AIV:6.yes.5.yes.3.2.11.yes.4.0 GM->UB/pad on MTE2
                                {
                                    bfloat16_t _pv = static_cast<bfloat16_t>(0.0f);
                                    uint16_t _pvb = 0u;
                                    __builtin_memcpy(&_pvb, &_pv, 2);
                                    set_mov_pad_val(static_cast<uint64_t>(_pvb));
                                    copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + ((static_cast<int64_t>(ltm_1) * 512)) * 16 / 8)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>((m0_1 + ltm_1)) * SX) + (static_cast<int64_t>(k_full) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(k_rem) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>((((32u - (static_cast<uint32_t>((static_cast<int64_t>(k_rem) * 2)) & 31u)) & 31u) / 2u)), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                                }
                            }
                            const int32_t _stop_30 = cact_1;
                            const int32_t _step_30 = static_cast<int32_t>(1);
                            for (int32_t ltc_1 = static_cast<int32_t>(0); (_step_30 > 0 ? ltc_1 < _stop_30 : ltc_1 > _stop_30); ltc_1 += _step_30) {
                                // AIV:6.yes.5.yes.3.2.11.yes.5.0 GM->UB/pad on MTE2
                                {
                                    bfloat16_t _pv = static_cast<bfloat16_t>(0.0f);
                                    uint16_t _pvb = 0u;
                                    __builtin_memcpy(&_pvb, &_pv, 2);
                                    set_mov_pad_val(static_cast<uint64_t>(_pvb));
                                    copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>(0)) * 7168 + ((static_cast<int64_t>(ltc_1) * 512)) * 16 / 8)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>((c0_1 + ltc_1)) * SW) + (static_cast<int64_t>(k_full) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(k_rem) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>((((32u - (static_cast<uint32_t>((static_cast<int64_t>(k_rem) * 2)) & 31u)) & 31u) / 2u)), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                                }
                            }
                            // AIV:6.yes.5.yes.3.2.11.yes.6 SetFlag on MTE2
                            {
                                set_flag(PIPE_MTE2, PIPE_V, EVENT_ID6);
                            }
                            // AIV:6.yes.5.yes.3.2.11.yes.7 WaitFlag on V
                            {
                                wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID6);
                            }
                            const int32_t _stop_31 = mact_1;
                            const int32_t _step_31 = static_cast<int32_t>(1);
                            for (int32_t cx_1 = static_cast<int32_t>(0); (_step_31 > 0 ? cx_1 < _stop_31 : cx_1 > _stop_31); cx_1 += _step_31) {
                                // AIV:6.yes.5.yes.3.2.11.yes.8.0 Vector/cast on V
                                {
                                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(137216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + ((static_cast<int64_t>(cx_1) * 512)) * 32 / 8));
                                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 5120 + ((static_cast<int64_t>(cx_1) * 512)) * 16 / 8));
                                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                                    vconv_bf162f32(_dst + (0), _src + (0), 8, 1, 1, 8, 4);
                                }
                            }
                            const int32_t _stop_32 = cact_1;
                            const int32_t _step_32 = static_cast<int32_t>(1);
                            for (int32_t cw_1 = static_cast<int32_t>(0); (_step_32 > 0 ? cw_1 < _stop_32 : cw_1 > _stop_32); cw_1 += _step_32) {
                                // AIV:6.yes.5.yes.3.2.11.yes.9.0 Vector/cast on V
                                {
                                    __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(24576 + static_cast<int64_t>(static_cast<int32_t>(0)) * 14336 + ((static_cast<int64_t>(cw_1) * 512)) * 32 / 8));
                                    __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(10240 + static_cast<int64_t>(static_cast<int32_t>(0)) * 7168 + ((static_cast<int64_t>(cw_1) * 512)) * 16 / 8));
                                    set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                                    vconv_bf162f32(_dst + (0), _src + (0), 8, 1, 1, 8, 4);
                                }
                            }
                            // AIV:6.yes.5.yes.3.2.11.yes.10 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            const int32_t _stop_33 = mact_1;
                            const int32_t _step_33 = static_cast<int32_t>(1);
                            for (int32_t am_1 = static_cast<int32_t>(0); (_step_33 > 0 ? am_1 < _stop_33 : am_1 > _stop_33); am_1 += _step_33) {
                                const int32_t _stop_34 = cact_1;
                                const int32_t _step_34 = static_cast<int32_t>(1);
                                for (int32_t ac_1 = static_cast<int32_t>(0); (_step_34 > 0 ? ac_1 < _stop_34 : ac_1 > _stop_34); ac_1 += _step_34) {
                                    // AIV:6.yes.5.yes.3.2.11.yes.11.0.0 Vector/mla on V
                                    {
                                        __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 71680 + ((static_cast<int64_t>(am_1) * 3584) + (static_cast<int64_t>(ac_1) * 512)) * 32 / 8));
                                        __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(24576 + static_cast<int64_t>(static_cast<int32_t>(0)) * 14336 + ((static_cast<int64_t>(ac_1) * 512)) * 32 / 8));
                                        __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(137216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 10240 + ((static_cast<int64_t>(am_1) * 512)) * 32 / 8));
                                        set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                                        vmla(_dst + (0), _s0 + (0), _s1 + (0), 8, 1, 1, 1, 8, 8, 8);
                                    }
                                }
                            }
                            // AIV:6.yes.5.yes.3.2.11.yes.12 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            // AIV:6.yes.5.yes.3.2.11.yes.13 SetFlag on V
                            {
                                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID6);
                            }
                            // AIV:6.yes.5.yes.3.2.11.yes.14 WaitFlag on MTE2
                            {
                                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID6);
                            }
                        }
                        const int32_t _stop_35 = mact_1;
                        const int32_t _step_35 = static_cast<int32_t>(1);
                        for (int32_t em_1 = static_cast<int32_t>(0); (_step_35 > 0 ? em_1 < _stop_35 : em_1 > _stop_35); em_1 += _step_35) {
                            // AIV:6.yes.5.yes.3.2.12.0 Reduce/sum on V
                            {
                                auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 71680 + static_cast<int64_t>((em_1 * static_cast<int32_t>(14336)))));
                                auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(38912 + static_cast<int64_t>(static_cast<int32_t>(0)) * 224 + static_cast<int64_t>(static_cast<int32_t>(0))));
                                set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                                vcadd(_gr_dst + 0, _gr_src + 0, 56, 1, 1, 8, 0);
                            }
                            // AIV:6.yes.5.yes.3.2.12.1 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            // AIV:6.yes.5.yes.3.2.12.2 Reduce/sum on V
                            {
                                auto _gr_src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(38912 + static_cast<int64_t>(static_cast<int32_t>(0)) * 224 + 0));
                                auto _gr_dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(39168 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                set_vector_mask(0x0ULL, 0xFFULL);
                                vcadd(_gr_dst + 0, _gr_src + 0, 7, 1, 1, 1, 0);
                            }
                            // AIV:6.yes.5.yes.3.2.12.3 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            // AIV:6.yes.5.yes.3.2.12.4 Vector/cast on V
                            {
                                __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(39424 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(39168 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0));
                                set_vector_mask(0x0ULL, 0x7FULL);
                                vconv_f322bf16r(_dst + (0), _src + (0), 1, 1, 1, 4, 8);
                            }
                            // AIV:6.yes.5.yes.3.2.12.5 Barrier on V
                            {
                                pipe_barrier(PIPE_V);
                            }
                            // AIV:6.yes.5.yes.3.2.12.6 SetFlag on V
                            {
                                set_flag(PIPE_V, PIPE_MTE3, EVENT_ID3);
                            }
                            // AIV:6.yes.5.yes.3.2.12.7 WaitFlag on MTE3
                            {
                                wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID3);
                            }
                            // AIV:6.yes.5.yes.3.2.12.8 UB->GM/pad on MTE3
                            {
                                copy_ubuf_to_gm_align_b16(reinterpret_cast<__gm__ bfloat16_t*>(O + (static_cast<int64_t>((((static_cast<int64_t>((m0_1 + em_1)) * static_cast<int64_t>(N)) + static_cast<int64_t>(c0_1)) * static_cast<int32_t>(2))))), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(39424 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32 + 0)), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(cact_1) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                            }
                            // AIV:6.yes.5.yes.3.2.12.9 SetFlag on MTE3
                            {
                                set_flag(PIPE_MTE3, PIPE_V, EVENT_ID3);
                            }
                            // AIV:6.yes.5.yes.3.2.12.10 WaitFlag on V
                            {
                                wait_flag(PIPE_MTE3, PIPE_V, EVENT_ID3);
                            }
                        }
                    }
                }
            }
        }
        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
    }
}

extern "C" bool check_hc_down_silu_aiv_gemv_bk512_m5_c7_wide_scalars(int32_t M, int32_t K, int32_t N, int32_t RANK, int32_t WIDTH, int64_t SX, int64_t SW, int32_t HC) {
    return M >= static_cast<int32_t>(1) && M <= static_cast<int32_t>(8) && K >= static_cast<int32_t>(1) && K <= static_cast<int32_t>(4096) && N >= static_cast<int32_t>(1) && N <= static_cast<int32_t>(8) && RANK >= static_cast<int32_t>(1) && RANK <= static_cast<int32_t>(8) && WIDTH >= static_cast<int32_t>(2) && WIDTH <= static_cast<int32_t>(8) && SX >= static_cast<int64_t>(0LL) && SX <= static_cast<int64_t>(1073741824LL) && SW >= static_cast<int64_t>(0LL) && SW <= static_cast<int64_t>(1073741824LL) && HC >= static_cast<int32_t>(1) && HC <= static_cast<int32_t>(65536);
}

extern "C" void launch_hc_down_silu_aiv_gemv_bk512_m5_c7_wide(int32_t M, int32_t K, int32_t N, int32_t RANK, int32_t WIDTH, int64_t SX, int64_t SW, int32_t HC, void* X, void* W, void* O, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return;
    if (!check_hc_down_silu_aiv_gemv_bk512_m5_c7_wide_scalars(M, K, N, RANK, WIDTH, SX, SW, HC)) return;
    hc_down_silu_aiv_gemv_bk512_m5_c7_wide<<<block_dim, nullptr, stream>>>(M, K, N, RANK, WIDTH, SX, SW, HC, static_cast<uint8_t*>(X), static_cast<uint8_t*>(W), static_cast<uint8_t*>(O));
}

extern "C" bool check_launch_hc_down_silu_aiv_gemv_bk512_m5_c7_wide(int32_t M, int32_t K, int32_t N, int32_t RANK, int32_t WIDTH, int64_t SX, int64_t SW, int32_t HC, void* X, uint64_t X_bytes, void* W, uint64_t W_bytes, void* O, uint64_t O_bytes, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return false;
    if (!check_hc_down_silu_aiv_gemv_bk512_m5_c7_wide_scalars(M, K, N, RANK, WIDTH, SX, SW, HC)) return false;
    uint64_t _req_X = 34359738368ULL;
    uintptr_t _ptr_X = reinterpret_cast<uintptr_t>(X);
    if (!_ptr_X || _ptr_X % 32 || X_bytes < _req_X || _req_X > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_X < X_bytes) return false;
    uint64_t _req_W = 34359738368ULL;
    uintptr_t _ptr_W = reinterpret_cast<uintptr_t>(W);
    if (!_ptr_W || _ptr_W % 32 || W_bytes < _req_W || _req_W > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_W < W_bytes) return false;
    uint64_t _req_O = 2097152ULL;
    uintptr_t _ptr_O = reinterpret_cast<uintptr_t>(O);
    if (!_ptr_O || _ptr_O % 32 || O_bytes < _req_O || _req_O > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_O < O_bytes) return false;
    if (_ptr_X <= _ptr_O ? _ptr_O - _ptr_X < _req_X : _ptr_X - _ptr_O < _req_O) return false;
    if (_ptr_W <= _ptr_O ? _ptr_O - _ptr_W < _req_W : _ptr_W - _ptr_O < _req_O) return false;
    return true;
}
extern "C" bool launch_checked_hc_down_silu_aiv_gemv_bk512_m5_c7_wide(int32_t M, int32_t K, int32_t N, int32_t RANK, int32_t WIDTH, int64_t SX, int64_t SW, int32_t HC, void* X, uint64_t X_bytes, void* W, uint64_t W_bytes, void* O, uint64_t O_bytes, uint32_t block_dim, void* stream) {
    if (!check_launch_hc_down_silu_aiv_gemv_bk512_m5_c7_wide(M, K, N, RANK, WIDTH, SX, SW, HC, X, X_bytes, W, W_bytes, O, O_bytes, block_dim, stream)) return false;
    hc_down_silu_aiv_gemv_bk512_m5_c7_wide<<<block_dim, nullptr, stream>>>(M, K, N, RANK, WIDTH, SX, SW, HC, static_cast<uint8_t*>(X), static_cast<uint8_t*>(W), static_cast<uint8_t*>(O));
    return true;
}
