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
// Auto-generated standalone Ascend 910C Bare-CCE kernel for hc_down_silu (aic_splitk_bm64_k512).
// Target: dav-2201-bare (--cce-aicore-arch=dav-c220-cube), block_dim=24.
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

extern "C" __global__ __cube__ __aicore__ void hc_down_silu_aic_splitk_bm64_bn64_kl1_512_sk4(int32_t M, int32_t K, int32_t WIDTH, int32_t WS_STRIDE, int64_t SX, int64_t SW, GM_ADDR X, GM_ADDR W, GM_ADDR WS) {
    using namespace AscendC;
    KERNEL_TASK_TYPE_DEFAULT(KERNEL_TYPE_AIC_ONLY);
#if defined(__CCE_AICORE__) && !defined(__DAV_C220_CUBE__) && !(defined(__CCE_AICORE_ENABLE_MIX__) && __CCE_AICORE__ == 220)
#error "Pure-AIC dav-2201-bare kernel 'hc_down_silu_aic_splitk_bm64_bn64_kl1_512_sk4' requires --cce-aicore-arch=dav-c220-cube (or --npu-arch=dav-2201)"
#endif
    if ASCEND_IS_AIC {
        const int32_t block = GetBlockIdx();
        const int32_t sub = 0;
        const int32_t group = block;
        const int32_t rank = 0;
        // AIC:0 Bind on S
        int32_t sk_ntiles = floor_div(((WIDTH + static_cast<int32_t>(64)) - static_cast<int32_t>(1)), static_cast<int32_t>(64));
        // AIC:1 Bind on S
        int32_t sk_total = (sk_ntiles * static_cast<int32_t>(4));
        // AIC:2 Bind on S
        int32_t sk_kpanels = floor_div(floor_div(K, static_cast<int32_t>(512)), static_cast<int32_t>(4));
        // AIC:3 Bind on S
        int32_t sk_my = scalar_max(static_cast<int32_t>(0), floor_div((((sk_total - group) + static_cast<int32_t>(24)) - static_cast<int32_t>(1)), static_cast<int32_t>(24)));
        // AIC:4 SetFlag on FIX
        {
            set_flag(PIPE_FIX, PIPE_M, EVENT_ID4);
        }
        const int32_t _stop_0 = sk_my;
        const int32_t _step_0 = static_cast<int32_t>(1);
        for (int32_t ti = static_cast<int32_t>(0); (_step_0 > 0 ? ti < _stop_0 : ti > _stop_0); ti += _step_0) {
            // AIC:5.0 Bind on S
            int32_t sk_tid = (group + (ti * static_cast<int32_t>(24)));
            // AIC:5.1 Bind on S
            int32_t sk_nt = scalar_min((sk_ntiles - static_cast<int32_t>(1)), floor_div(sk_tid, static_cast<int32_t>(4)));
            // AIC:5.2 Bind on S
            int32_t sk_sp = floor_mod(sk_tid, static_cast<int32_t>(4));
            // AIC:5.3 Bind on S
            int32_t sk_n0 = (sk_nt * static_cast<int32_t>(64));
            // AIC:5.4 Bind on S
            int32_t sk_nact = scalar_min(static_cast<int32_t>(64), (WIDTH - sk_n0));
            // AIC:5.5 WaitFlag on M
            {
                wait_flag(PIPE_FIX, PIPE_M, EVENT_ID4);
            }
            // AIC:5.6 Bind on S
            int32_t l0b_sk = ((ti * (sk_kpanels + static_cast<int32_t>(2))) * static_cast<int32_t>(2));
            // AIC:5.7 SetFlag on M
            {
                set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
            }
            // AIC:5.8 SetFlag on M
            {
                set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
            }
            // AIC:5.9 Bind on S
            int32_t pairs_sk = floor_div(sk_kpanels, static_cast<int32_t>(2));
            // AIC:5.10 Bind on S
            int32_t odd_sk = floor_mod(sk_kpanels, static_cast<int32_t>(2));
            if ((pairs_sk > static_cast<int32_t>(0))) {
                // AIC:5.11.yes.0 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(static_cast<int32_t>(0)) * SX) + (static_cast<int64_t>(((sk_sp * sk_kpanels) + static_cast<int32_t>(0))) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(M), static_cast<uint16_t>(static_cast<int32_t>(512)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                }
                // AIC:5.11.yes.1 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(sk_n0) * SW) + (static_cast<int64_t>(((sk_sp * sk_kpanels) + static_cast<int32_t>(0))) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(sk_nact), static_cast<uint16_t>(static_cast<int32_t>(512)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                }
                // AIC:5.11.yes.2 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                }
                // AIC:5.11.yes.3 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(static_cast<int32_t>(0)) * SX) + (static_cast<int64_t>(((sk_sp * sk_kpanels) + static_cast<int32_t>(1))) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(M), static_cast<uint16_t>(static_cast<int32_t>(512)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                }
                // AIC:5.11.yes.4 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(sk_n0) * SW) + (static_cast<int64_t>(((sk_sp * sk_kpanels) + static_cast<int32_t>(1))) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(sk_nact), static_cast<uint16_t>(static_cast<int32_t>(512)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                }
                // AIC:5.11.yes.5 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID1);
                }
                // AIC:5.11.yes.6 WaitFlag on MTE1
                {
                    wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                }
                // AIC:5.11.yes.7 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:5.11.yes.8 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                        #pragma unroll
                        for (uint32_t _li = 0; _li < 4u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 4096u, _ld_src + _li * 256u, 0, 16, 4, 0, false);
                        }
                    }
                }
                // AIC:5.11.yes.9 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, 64, 1, 0, false);
                }
                // AIC:5.11.yes.10 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:5.11.yes.11 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                // AIC:5.11.yes.12 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(256))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma unroll
                        for (uint32_t _li = 0; _li < 4u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 4096u, _ld_src + _li * 256u, 0, 16, 4, 0, false);
                        }
                    }
                }
                // AIC:5.11.yes.13 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(256))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 64, 1, 0, false);
                }
                // AIC:5.11.yes.14 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:5.11.yes.15 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                }
                // AIC:5.11.yes.16 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:5.11.yes.17 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(256)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, true);
                }
                // AIC:5.11.yes.18 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:5.11.yes.19 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:5.11.yes.20 Barrier on M
                {
                    pipe_barrier(PIPE_M);
                }
                // AIC:5.11.yes.21 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(256)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                }
                // AIC:5.11.yes.22 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                const int32_t _stop_1 = pairs_sk;
                const int32_t _step_1 = static_cast<int32_t>(1);
                for (int32_t pp_sk = static_cast<int32_t>(1); (_step_1 > 0 ? pp_sk < _stop_1 : pp_sk > _stop_1); pp_sk += _step_1) {
                    // AIC:5.11.yes.23.0 Bind on S
                    int32_t pe_sk = (pp_sk * static_cast<int32_t>(2));
                    // AIC:5.11.yes.23.1 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                    // AIC:5.11.yes.23.2 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(static_cast<int32_t>(0)) * SX) + (static_cast<int64_t>(((sk_sp * sk_kpanels) + pe_sk)) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(M), static_cast<uint16_t>(static_cast<int32_t>(512)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                    }
                    // AIC:5.11.yes.23.3 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(sk_n0) * SW) + (static_cast<int64_t>(((sk_sp * sk_kpanels) + pe_sk)) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(sk_nact), static_cast<uint16_t>(static_cast<int32_t>(512)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                    }
                    // AIC:5.11.yes.23.4 SetFlag on MTE2
                    {
                        set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                    }
                    // AIC:5.11.yes.23.5 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID1);
                    }
                    // AIC:5.11.yes.23.6 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:5.11.yes.23.7 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma unroll
                            for (uint32_t _li = 0; _li < 4u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 4096u, _ld_src + _li * 256u, 0, 16, 4, 0, false);
                            }
                        }
                    }
                    // AIC:5.11.yes.23.8 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, 64, 1, 0, false);
                    }
                    // AIC:5.11.yes.23.9 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:5.11.yes.23.10 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:5.11.yes.23.11 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(256))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma unroll
                            for (uint32_t _li = 0; _li < 4u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 4096u, _ld_src + _li * 256u, 0, 16, 4, 0, false);
                            }
                        }
                    }
                    // AIC:5.11.yes.23.12 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(256))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 64, 1, 0, false);
                    }
                    // AIC:5.11.yes.23.13 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:5.11.yes.23.14 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                    // AIC:5.11.yes.23.15 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:5.11.yes.23.16 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:5.11.yes.23.17 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(256)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:5.11.yes.23.18 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:5.11.yes.23.19 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:5.11.yes.23.20 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:5.11.yes.23.21 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(256)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:5.11.yes.23.22 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:5.11.yes.23.23 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                    // AIC:5.11.yes.23.24 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(static_cast<int32_t>(0)) * SX) + (static_cast<int64_t>(((sk_sp * sk_kpanels) + (pe_sk + static_cast<int32_t>(1)))) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(M), static_cast<uint16_t>(static_cast<int32_t>(512)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                    }
                    // AIC:5.11.yes.23.25 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(sk_n0) * SW) + (static_cast<int64_t>(((sk_sp * sk_kpanels) + (pe_sk + static_cast<int32_t>(1)))) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(sk_nact), static_cast<uint16_t>(static_cast<int32_t>(512)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                    }
                    // AIC:5.11.yes.23.26 SetFlag on MTE2
                    {
                        set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID1);
                    }
                    // AIC:5.11.yes.23.27 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                    }
                    // AIC:5.11.yes.23.28 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:5.11.yes.23.29 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma unroll
                            for (uint32_t _li = 0; _li < 4u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 4096u, _ld_src + _li * 256u, 0, 16, 4, 0, false);
                            }
                        }
                    }
                    // AIC:5.11.yes.23.30 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, 64, 1, 0, false);
                    }
                    // AIC:5.11.yes.23.31 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:5.11.yes.23.32 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:5.11.yes.23.33 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(256))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma unroll
                            for (uint32_t _li = 0; _li < 4u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 4096u, _ld_src + _li * 256u, 0, 16, 4, 0, false);
                            }
                        }
                    }
                    // AIC:5.11.yes.23.34 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(256))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 64, 1, 0, false);
                    }
                    // AIC:5.11.yes.23.35 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:5.11.yes.23.36 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                    // AIC:5.11.yes.23.37 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:5.11.yes.23.38 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:5.11.yes.23.39 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(256)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:5.11.yes.23.40 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:5.11.yes.23.41 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:5.11.yes.23.42 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:5.11.yes.23.43 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(256)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:5.11.yes.23.44 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                }
                if ((odd_sk > static_cast<int32_t>(0))) {
                    // AIC:5.11.yes.24.yes.0 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                    // AIC:5.11.yes.24.yes.1 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(static_cast<int32_t>(0)) * SX) + (static_cast<int64_t>(((sk_sp * sk_kpanels) + (pairs_sk * static_cast<int32_t>(2)))) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(M), static_cast<uint16_t>(static_cast<int32_t>(512)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                    }
                    // AIC:5.11.yes.24.yes.2 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(sk_n0) * SW) + (static_cast<int64_t>(((sk_sp * sk_kpanels) + (pairs_sk * static_cast<int32_t>(2)))) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(sk_nact), static_cast<uint16_t>(static_cast<int32_t>(512)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                    }
                    // AIC:5.11.yes.24.yes.3 SetFlag on MTE2
                    {
                        set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                    }
                    // AIC:5.11.yes.24.yes.4 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID1);
                    }
                    // AIC:5.11.yes.24.yes.5 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:5.11.yes.24.yes.6 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma unroll
                            for (uint32_t _li = 0; _li < 4u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 4096u, _ld_src + _li * 256u, 0, 16, 4, 0, false);
                            }
                        }
                    }
                    // AIC:5.11.yes.24.yes.7 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, 64, 1, 0, false);
                    }
                    // AIC:5.11.yes.24.yes.8 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:5.11.yes.24.yes.9 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:5.11.yes.24.yes.10 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(256))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma unroll
                            for (uint32_t _li = 0; _li < 4u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 4096u, _ld_src + _li * 256u, 0, 16, 4, 0, false);
                            }
                        }
                    }
                    // AIC:5.11.yes.24.yes.11 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(256))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 64, 1, 0, false);
                    }
                    // AIC:5.11.yes.24.yes.12 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:5.11.yes.24.yes.13 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                    // AIC:5.11.yes.24.yes.14 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:5.11.yes.24.yes.15 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:5.11.yes.24.yes.16 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(256)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:5.11.yes.24.yes.17 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:5.11.yes.24.yes.18 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:5.11.yes.24.yes.19 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:5.11.yes.24.yes.20 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(256)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:5.11.yes.24.yes.21 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:5.11.yes.24.yes.22 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                    // AIC:5.11.yes.24.yes.23 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                    }
                    // AIC:5.11.yes.24.yes.24 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:5.11.yes.24.yes.25 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma unroll
                            for (uint32_t _li = 0; _li < 4u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 4096u, _ld_src + _li * 256u, 0, 16, 4, 0, false);
                            }
                        }
                    }
                    // AIC:5.11.yes.24.yes.26 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, 64, 1, 0, false);
                    }
                    // AIC:5.11.yes.24.yes.27 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:5.11.yes.24.yes.28 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:5.11.yes.24.yes.29 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(256))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma unroll
                            for (uint32_t _li = 0; _li < 4u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 4096u, _ld_src + _li * 256u, 0, 16, 4, 0, false);
                            }
                        }
                    }
                    // AIC:5.11.yes.24.yes.30 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(256))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 64, 1, 0, false);
                    }
                    // AIC:5.11.yes.24.yes.31 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:5.11.yes.24.yes.32 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                    // AIC:5.11.yes.24.yes.33 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:5.11.yes.24.yes.34 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:5.11.yes.24.yes.35 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(256)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:5.11.yes.24.yes.36 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:5.11.yes.24.yes.37 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:5.11.yes.24.yes.38 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:5.11.yes.24.yes.39 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(256)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:5.11.yes.24.yes.40 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:5.11.yes.24.yes.41 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                } else {
                    // AIC:5.11.yes.24.no.0 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                    // AIC:5.11.yes.24.no.1 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID1);
                    }
                    // AIC:5.11.yes.24.no.2 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:5.11.yes.24.no.3 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma unroll
                            for (uint32_t _li = 0; _li < 4u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 4096u, _ld_src + _li * 256u, 0, 16, 4, 0, false);
                            }
                        }
                    }
                    // AIC:5.11.yes.24.no.4 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, 64, 1, 0, false);
                    }
                    // AIC:5.11.yes.24.no.5 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:5.11.yes.24.no.6 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:5.11.yes.24.no.7 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(256))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma unroll
                            for (uint32_t _li = 0; _li < 4u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 4096u, _ld_src + _li * 256u, 0, 16, 4, 0, false);
                            }
                        }
                    }
                    // AIC:5.11.yes.24.no.8 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(256))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 64, 1, 0, false);
                    }
                    // AIC:5.11.yes.24.no.9 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:5.11.yes.24.no.10 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                    // AIC:5.11.yes.24.no.11 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:5.11.yes.24.no.12 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:5.11.yes.24.no.13 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(256)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:5.11.yes.24.no.14 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:5.11.yes.24.no.15 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:5.11.yes.24.no.16 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:5.11.yes.24.no.17 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(256)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:5.11.yes.24.no.18 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:5.11.yes.24.no.19 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                }
            } else {
                // AIC:5.11.no.0 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(static_cast<int32_t>(0)) * SX) + (static_cast<int64_t>(((sk_sp * sk_kpanels) + static_cast<int32_t>(0))) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(M), static_cast<uint16_t>(static_cast<int32_t>(512)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                }
                // AIC:5.11.no.1 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(sk_n0) * SW) + (static_cast<int64_t>(((sk_sp * sk_kpanels) + static_cast<int32_t>(0))) * static_cast<int32_t>(512))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(sk_nact), static_cast<uint16_t>(static_cast<int32_t>(512)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                }
                // AIC:5.11.no.2 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                }
                // AIC:5.11.no.3 WaitFlag on MTE1
                {
                    wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                }
                // AIC:5.11.no.4 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:5.11.no.5 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                        #pragma unroll
                        for (uint32_t _li = 0; _li < 4u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 4096u, _ld_src + _li * 256u, 0, 16, 4, 0, false);
                        }
                    }
                }
                // AIC:5.11.no.6 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, 64, 1, 0, false);
                }
                // AIC:5.11.no.7 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:5.11.no.8 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                // AIC:5.11.no.9 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(256))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma unroll
                        for (uint32_t _li = 0; _li < 4u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 4096u, _ld_src + _li * 256u, 0, 16, 4, 0, false);
                        }
                    }
                }
                // AIC:5.11.no.10 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(256))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 64, 1, 0, false);
                }
                // AIC:5.11.no.11 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:5.11.no.12 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                }
                // AIC:5.11.no.13 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:5.11.no.14 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(256)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, true);
                }
                // AIC:5.11.no.15 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:5.11.no.16 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:5.11.no.17 Barrier on M
                {
                    pipe_barrier(PIPE_M);
                }
                // AIC:5.11.no.18 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(256)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                }
                // AIC:5.11.no.19 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                // AIC:5.11.no.20 WaitFlag on MTE2
                {
                    wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                }
            }
            // AIC:5.12 WaitFlag on MTE1
            {
                wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
            }
            // AIC:5.13 WaitFlag on MTE1
            {
                wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
            }
            // AIC:5.14 SetFlag on M
            {
                set_flag(PIPE_M, PIPE_FIX, EVENT_ID4);
            }
            // AIC:5.15 WaitFlag on FIX
            {
                wait_flag(PIPE_M, PIPE_FIX, EVENT_ID4);
            }
            // AIC:5.16 L0C->GM/fix on FIX
            {
                set_nd_para(1ULL);
                copy_matrix_cc_to_gm(reinterpret_cast<__gm__ float*>(WS + (static_cast<int64_t>(((((static_cast<int64_t>(sk_sp) * static_cast<int32_t>(64)) * static_cast<int64_t>(WS_STRIDE)) + static_cast<int64_t>(sk_n0)) * static_cast<int32_t>(4))))), reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), 0, static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint32_t>(WS_STRIDE), static_cast<uint16_t>((((static_cast<uint32_t>(static_cast<int32_t>(64)) + 15u) / 16u) * 16u)), 0, NoQuant, 0, false, true);
            }
            // AIC:5.17 SetFlag on FIX
            {
                set_flag(PIPE_FIX, PIPE_M, EVENT_ID4);
            }
        }
        // AIC:6 WaitFlag on M
        {
            wait_flag(PIPE_FIX, PIPE_M, EVENT_ID4);
        }
    }
}

extern "C" bool check_hc_down_silu_aic_splitk_bm64_bn64_kl1_512_sk4_scalars(int32_t M, int32_t K, int32_t WIDTH, int32_t WS_STRIDE, int64_t SX, int64_t SW) {
    return M >= static_cast<int32_t>(1) && M <= static_cast<int32_t>(64) && K >= static_cast<int32_t>(2048) && K <= static_cast<int32_t>(65535) && (K % static_cast<int32_t>(2048) == 0) && WIDTH >= static_cast<int32_t>(1) && WIDTH <= static_cast<int32_t>(8192) && WS_STRIDE >= static_cast<int32_t>(64) && WS_STRIDE <= static_cast<int32_t>(8192) && (WS_STRIDE % static_cast<int32_t>(16) == 0) && SX >= static_cast<int64_t>(512LL) && SX <= static_cast<int64_t>(65535LL) && SW >= static_cast<int64_t>(512LL) && SW <= static_cast<int64_t>(65535LL);
}

extern "C" void launch_hc_down_silu_aic_splitk_bm64_bn64_kl1_512_sk4(int32_t M, int32_t K, int32_t WIDTH, int32_t WS_STRIDE, int64_t SX, int64_t SW, void* X, void* W, void* WS, uint32_t block_dim, void* stream) {
    if (block_dim != 24) return;
    if (!check_hc_down_silu_aic_splitk_bm64_bn64_kl1_512_sk4_scalars(M, K, WIDTH, WS_STRIDE, SX, SW)) return;
    hc_down_silu_aic_splitk_bm64_bn64_kl1_512_sk4<<<block_dim, nullptr, stream>>>(M, K, WIDTH, WS_STRIDE, SX, SW, static_cast<uint8_t*>(X), static_cast<uint8_t*>(W), static_cast<uint8_t*>(WS));
}

extern "C" bool check_launch_hc_down_silu_aic_splitk_bm64_bn64_kl1_512_sk4(int32_t M, int32_t K, int32_t WIDTH, int32_t WS_STRIDE, int64_t SX, int64_t SW, void* X, uint64_t X_bytes, void* W, uint64_t W_bytes, void* WS, uint64_t WS_bytes, uint32_t block_dim, void* stream) {
    if (block_dim != 24) return false;
    if (!check_hc_down_silu_aic_splitk_bm64_bn64_kl1_512_sk4_scalars(M, K, WIDTH, WS_STRIDE, SX, SW)) return false;
    uint64_t _req_X = 8589934592ULL;
    uintptr_t _ptr_X = reinterpret_cast<uintptr_t>(X);
    if (!_ptr_X || _ptr_X % 32 || X_bytes < _req_X || _req_X > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_X < X_bytes) return false;
    uint64_t _req_W = 8589934592ULL;
    uintptr_t _ptr_W = reinterpret_cast<uintptr_t>(W);
    if (!_ptr_W || _ptr_W % 32 || W_bytes < _req_W || _req_W > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_W < W_bytes) return false;
    uint64_t _req_WS = 1073741824ULL;
    uintptr_t _ptr_WS = reinterpret_cast<uintptr_t>(WS);
    if (!_ptr_WS || _ptr_WS % 32 || WS_bytes < _req_WS || _req_WS > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_WS < WS_bytes) return false;
    if (_ptr_X <= _ptr_WS ? _ptr_WS - _ptr_X < _req_X : _ptr_X - _ptr_WS < _req_WS) return false;
    if (_ptr_W <= _ptr_WS ? _ptr_WS - _ptr_W < _req_W : _ptr_W - _ptr_WS < _req_WS) return false;
    return true;
}
extern "C" bool launch_checked_hc_down_silu_aic_splitk_bm64_bn64_kl1_512_sk4(int32_t M, int32_t K, int32_t WIDTH, int32_t WS_STRIDE, int64_t SX, int64_t SW, void* X, uint64_t X_bytes, void* W, uint64_t W_bytes, void* WS, uint64_t WS_bytes, uint32_t block_dim, void* stream) {
    if (!check_launch_hc_down_silu_aic_splitk_bm64_bn64_kl1_512_sk4(M, K, WIDTH, WS_STRIDE, SX, SW, X, X_bytes, W, W_bytes, WS, WS_bytes, block_dim, stream)) return false;
    hc_down_silu_aic_splitk_bm64_bn64_kl1_512_sk4<<<block_dim, nullptr, stream>>>(M, K, WIDTH, WS_STRIDE, SX, SW, static_cast<uint8_t*>(X), static_cast<uint8_t*>(W), static_cast<uint8_t*>(WS));
    return true;
}
