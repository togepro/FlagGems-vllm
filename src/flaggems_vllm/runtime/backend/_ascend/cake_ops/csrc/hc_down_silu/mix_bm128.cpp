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
// Auto-generated standalone Ascend 910C Bare-CCE kernel for hc_down_silu (mix_bm128).
// Target: dav-2201-bare (--npu-arch=dav-2201), block_dim=24.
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

#include "acl/acl_rt.h"
extern "C" __global__ __aicore__ void hc_down_silu_mix_bm128_bn64_kl1_256_kl0_128(int32_t M, int32_t K, int32_t N, int32_t RANK, int32_t WIDTH, int64_t SX, int64_t SW, int32_t HC, GM_ADDR X, GM_ADDR W, GM_ADDR O, GM_ADDR ring, uint64_t _cake_ffts) {
    using namespace AscendC;
    KERNEL_TASK_TYPE_DEFAULT(KERNEL_TYPE_MIX_AIC_1_2);
    #ifdef CAKE_910C_ICACHE_PRELOAD
    icache_preload(CAKE_910C_ICACHE_PRELOAD);
    #endif
    set_ffts_base_addr(_cake_ffts);
    if ASCEND_IS_AIC {
        const int32_t block = GetBlockIdx();
        const int32_t sub = 0;
        const int32_t group = block;
        const int32_t rank = 0;
        // AIC:0 Bind on S
        int32_t c_mtiles = floor_div(((M + static_cast<int32_t>(128)) - static_cast<int32_t>(1)), static_cast<int32_t>(128));
        // AIC:1 Bind on S
        int32_t c_ntiles = floor_div(((WIDTH + static_cast<int32_t>(64)) - static_cast<int32_t>(1)), static_cast<int32_t>(64));
        // AIC:2 Bind on S
        int32_t c_total = (c_mtiles * c_ntiles);
        // AIC:3 Bind on S
        int32_t c_kpanels = floor_div(K, static_cast<int32_t>(256));
        // AIC:4 Bind on S
        int32_t c_my = scalar_max(static_cast<int32_t>(0), floor_div((((c_total - group) + static_cast<int32_t>(24)) - static_cast<int32_t>(1)), static_cast<int32_t>(24)));
        // AIC:5 SetFlag on FIX
        {
            set_flag(PIPE_FIX, PIPE_M, EVENT_ID4);
        }
        const int32_t _stop_0 = c_my;
        const int32_t _step_0 = static_cast<int32_t>(1);
        for (int32_t ti = static_cast<int32_t>(0); (_step_0 > 0 ? ti < _stop_0 : ti > _stop_0); ti += _step_0) {
            // AIC:6.0 Bind on S
            int32_t c_tid = (group + (ti * static_cast<int32_t>(24)));
            // AIC:6.1 Bind on S
            int32_t c_mt = scalar_min((c_mtiles - static_cast<int32_t>(1)), floor_div(c_tid, c_ntiles));
            // AIC:6.2 Bind on S
            int32_t c_nt = floor_mod(c_tid, c_ntiles);
            // AIC:6.3 Bind on S
            int32_t c_m0 = (c_mt * static_cast<int32_t>(128));
            // AIC:6.4 Bind on S
            int32_t c_n0 = (c_nt * static_cast<int32_t>(64));
            // AIC:6.5 Bind on S
            int32_t c_mact = scalar_min(static_cast<int32_t>(128), (M - c_m0));
            // AIC:6.6 Bind on S
            int32_t c_nact = scalar_min(static_cast<int32_t>(64), (WIDTH - c_n0));
            // AIC:6.7 WaitFlag on M
            {
                wait_flag(PIPE_FIX, PIPE_M, EVENT_ID4);
            }
            // AIC:6.8 Bind on S
            int32_t l0b_mix = ((ti * (c_kpanels + static_cast<int32_t>(2))) * static_cast<int32_t>(2));
            // AIC:6.9 SetFlag on M
            {
                set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
            }
            // AIC:6.10 SetFlag on M
            {
                set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
            }
            // AIC:6.11 Bind on S
            int32_t pairs_mix = floor_div(c_kpanels, static_cast<int32_t>(2));
            // AIC:6.12 Bind on S
            int32_t odd_mix = floor_mod(c_kpanels, static_cast<int32_t>(2));
            if ((pairs_mix > static_cast<int32_t>(0))) {
                // AIC:6.13.yes.0 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(c_m0) * SX) + (static_cast<int64_t>((static_cast<int32_t>(0) + static_cast<int32_t>(0))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(c_mact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                }
                // AIC:6.13.yes.1 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(c_n0) * SW) + (static_cast<int64_t>((static_cast<int32_t>(0) + static_cast<int32_t>(0))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(c_nact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                }
                // AIC:6.13.yes.2 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                }
                // AIC:6.13.yes.3 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(c_m0) * SX) + (static_cast<int64_t>((static_cast<int32_t>(0) + static_cast<int32_t>(1))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(c_mact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                }
                // AIC:6.13.yes.4 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(c_n0) * SW) + (static_cast<int64_t>((static_cast<int32_t>(0) + static_cast<int32_t>(1))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(c_nact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                }
                // AIC:6.13.yes.5 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID1);
                }
                // AIC:6.13.yes.6 WaitFlag on MTE1
                {
                    wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                }
                // AIC:6.13.yes.7 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:6.13.yes.8 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 2048u, _ld_src + _li * 256u, 0, 8, 8, 0, false);
                        }
                    }
                }
                // AIC:6.13.yes.9 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), 0, 32, 1, 0, false);
                }
                // AIC:6.13.yes.10 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:6.13.yes.11 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                // AIC:6.13.yes.12 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 2048u, _ld_src + _li * 256u, 0, 8, 8, 0, false);
                        }
                    }
                }
                // AIC:6.13.yes.13 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                }
                // AIC:6.13.yes.14 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:6.13.yes.15 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                }
                // AIC:6.13.yes.16 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:6.13.yes.17 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, true);
                }
                // AIC:6.13.yes.18 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:6.13.yes.19 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:6.13.yes.20 Barrier on M
                {
                    pipe_barrier(PIPE_M);
                }
                // AIC:6.13.yes.21 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                }
                // AIC:6.13.yes.22 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                const int32_t _stop_1 = pairs_mix;
                const int32_t _step_1 = static_cast<int32_t>(1);
                for (int32_t pp_mix = static_cast<int32_t>(1); (_step_1 > 0 ? pp_mix < _stop_1 : pp_mix > _stop_1); pp_mix += _step_1) {
                    // AIC:6.13.yes.23.0 Bind on S
                    int32_t pe_mix = (pp_mix * static_cast<int32_t>(2));
                    // AIC:6.13.yes.23.1 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                    // AIC:6.13.yes.23.2 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(c_m0) * SX) + (static_cast<int64_t>((static_cast<int32_t>(0) + pe_mix)) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(c_mact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                    }
                    // AIC:6.13.yes.23.3 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(c_n0) * SW) + (static_cast<int64_t>((static_cast<int32_t>(0) + pe_mix)) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(c_nact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                    }
                    // AIC:6.13.yes.23.4 SetFlag on MTE2
                    {
                        set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                    }
                    // AIC:6.13.yes.23.5 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID1);
                    }
                    // AIC:6.13.yes.23.6 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:6.13.yes.23.7 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 2048u, _ld_src + _li * 256u, 0, 8, 8, 0, false);
                            }
                        }
                    }
                    // AIC:6.13.yes.23.8 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), 0, 32, 1, 0, false);
                    }
                    // AIC:6.13.yes.23.9 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:6.13.yes.23.10 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:6.13.yes.23.11 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 2048u, _ld_src + _li * 256u, 0, 8, 8, 0, false);
                            }
                        }
                    }
                    // AIC:6.13.yes.23.12 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:6.13.yes.23.13 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:6.13.yes.23.14 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                    // AIC:6.13.yes.23.15 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:6.13.yes.23.16 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:6.13.yes.23.17 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:6.13.yes.23.18 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:6.13.yes.23.19 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:6.13.yes.23.20 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:6.13.yes.23.21 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:6.13.yes.23.22 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:6.13.yes.23.23 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                    // AIC:6.13.yes.23.24 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(c_m0) * SX) + (static_cast<int64_t>((static_cast<int32_t>(0) + (pe_mix + static_cast<int32_t>(1)))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(c_mact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                    }
                    // AIC:6.13.yes.23.25 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(c_n0) * SW) + (static_cast<int64_t>((static_cast<int32_t>(0) + (pe_mix + static_cast<int32_t>(1)))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(c_nact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                    }
                    // AIC:6.13.yes.23.26 SetFlag on MTE2
                    {
                        set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID1);
                    }
                    // AIC:6.13.yes.23.27 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                    }
                    // AIC:6.13.yes.23.28 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:6.13.yes.23.29 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 2048u, _ld_src + _li * 256u, 0, 8, 8, 0, false);
                            }
                        }
                    }
                    // AIC:6.13.yes.23.30 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), 0, 32, 1, 0, false);
                    }
                    // AIC:6.13.yes.23.31 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:6.13.yes.23.32 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:6.13.yes.23.33 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 2048u, _ld_src + _li * 256u, 0, 8, 8, 0, false);
                            }
                        }
                    }
                    // AIC:6.13.yes.23.34 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:6.13.yes.23.35 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:6.13.yes.23.36 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                    // AIC:6.13.yes.23.37 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:6.13.yes.23.38 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:6.13.yes.23.39 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:6.13.yes.23.40 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:6.13.yes.23.41 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:6.13.yes.23.42 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:6.13.yes.23.43 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:6.13.yes.23.44 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                }
                if ((odd_mix > static_cast<int32_t>(0))) {
                    // AIC:6.13.yes.24.yes.0 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                    // AIC:6.13.yes.24.yes.1 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(c_m0) * SX) + (static_cast<int64_t>((static_cast<int32_t>(0) + (pairs_mix * static_cast<int32_t>(2)))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(c_mact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                    }
                    // AIC:6.13.yes.24.yes.2 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(c_n0) * SW) + (static_cast<int64_t>((static_cast<int32_t>(0) + (pairs_mix * static_cast<int32_t>(2)))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(c_nact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                    }
                    // AIC:6.13.yes.24.yes.3 SetFlag on MTE2
                    {
                        set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                    }
                    // AIC:6.13.yes.24.yes.4 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID1);
                    }
                    // AIC:6.13.yes.24.yes.5 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:6.13.yes.24.yes.6 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 2048u, _ld_src + _li * 256u, 0, 8, 8, 0, false);
                            }
                        }
                    }
                    // AIC:6.13.yes.24.yes.7 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), 0, 32, 1, 0, false);
                    }
                    // AIC:6.13.yes.24.yes.8 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:6.13.yes.24.yes.9 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:6.13.yes.24.yes.10 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 2048u, _ld_src + _li * 256u, 0, 8, 8, 0, false);
                            }
                        }
                    }
                    // AIC:6.13.yes.24.yes.11 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:6.13.yes.24.yes.12 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:6.13.yes.24.yes.13 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                    // AIC:6.13.yes.24.yes.14 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:6.13.yes.24.yes.15 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:6.13.yes.24.yes.16 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:6.13.yes.24.yes.17 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:6.13.yes.24.yes.18 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:6.13.yes.24.yes.19 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:6.13.yes.24.yes.20 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:6.13.yes.24.yes.21 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:6.13.yes.24.yes.22 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                    // AIC:6.13.yes.24.yes.23 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                    }
                    // AIC:6.13.yes.24.yes.24 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:6.13.yes.24.yes.25 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 2048u, _ld_src + _li * 256u, 0, 8, 8, 0, false);
                            }
                        }
                    }
                    // AIC:6.13.yes.24.yes.26 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), 0, 32, 1, 0, false);
                    }
                    // AIC:6.13.yes.24.yes.27 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:6.13.yes.24.yes.28 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:6.13.yes.24.yes.29 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 2048u, _ld_src + _li * 256u, 0, 8, 8, 0, false);
                            }
                        }
                    }
                    // AIC:6.13.yes.24.yes.30 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:6.13.yes.24.yes.31 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:6.13.yes.24.yes.32 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                    // AIC:6.13.yes.24.yes.33 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:6.13.yes.24.yes.34 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:6.13.yes.24.yes.35 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:6.13.yes.24.yes.36 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:6.13.yes.24.yes.37 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:6.13.yes.24.yes.38 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:6.13.yes.24.yes.39 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:6.13.yes.24.yes.40 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:6.13.yes.24.yes.41 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                } else {
                    // AIC:6.13.yes.24.no.0 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                    // AIC:6.13.yes.24.no.1 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID1);
                    }
                    // AIC:6.13.yes.24.no.2 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:6.13.yes.24.no.3 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 2048u, _ld_src + _li * 256u, 0, 8, 8, 0, false);
                            }
                        }
                    }
                    // AIC:6.13.yes.24.no.4 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), 0, 32, 1, 0, false);
                    }
                    // AIC:6.13.yes.24.no.5 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:6.13.yes.24.no.6 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:6.13.yes.24.no.7 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 2048u, _ld_src + _li * 256u, 0, 8, 8, 0, false);
                            }
                        }
                    }
                    // AIC:6.13.yes.24.no.8 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:6.13.yes.24.no.9 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:6.13.yes.24.no.10 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                    // AIC:6.13.yes.24.no.11 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:6.13.yes.24.no.12 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:6.13.yes.24.no.13 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:6.13.yes.24.no.14 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:6.13.yes.24.no.15 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:6.13.yes.24.no.16 Barrier on M
                    {
                        pipe_barrier(PIPE_M);
                    }
                    // AIC:6.13.yes.24.no.17 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                    }
                    // AIC:6.13.yes.24.no.18 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:6.13.yes.24.no.19 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                }
            } else {
                // AIC:6.13.no.0 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(c_m0) * SX) + (static_cast<int64_t>((static_cast<int32_t>(0) + static_cast<int32_t>(0))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(c_mact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                }
                // AIC:6.13.no.1 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(c_n0) * SW) + (static_cast<int64_t>((static_cast<int32_t>(0) + static_cast<int32_t>(0))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(c_nact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(64)), 1, 0);
                }
                // AIC:6.13.no.2 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                }
                // AIC:6.13.no.3 WaitFlag on MTE1
                {
                    wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                }
                // AIC:6.13.no.4 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:6.13.no.5 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 2048u, _ld_src + _li * 256u, 0, 8, 8, 0, false);
                        }
                    }
                }
                // AIC:6.13.no.6 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), 0, 32, 1, 0, false);
                }
                // AIC:6.13.no.7 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:6.13.no.8 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                // AIC:6.13.no.9 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 2048u, _ld_src + _li * 256u, 0, 8, 8, 0, false);
                        }
                    }
                }
                // AIC:6.13.no.10 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 4 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                }
                // AIC:6.13.no.11 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:6.13.no.12 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                }
                // AIC:6.13.no.13 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:6.13.no.14 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, true);
                }
                // AIC:6.13.no.15 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:6.13.no.16 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:6.13.no.17 Barrier on M
                {
                    pipe_barrier(PIPE_M);
                }
                // AIC:6.13.no.18 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 32768 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), 0, false, false, false);
                }
                // AIC:6.13.no.19 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                // AIC:6.13.no.20 WaitFlag on MTE2
                {
                    wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                }
            }
            // AIC:6.14 WaitFlag on MTE1
            {
                wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
            }
            // AIC:6.15 WaitFlag on MTE1
            {
                wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
            }
            if ((ti >= static_cast<int32_t>(2))) {
                // AIC:6.16.yes.0 WaitFlag on FIX
                {
                    wait_flag_dev(1);
                }
            }
            // AIC:6.17 SetFlag on M
            {
                set_flag(PIPE_M, PIPE_FIX, EVENT_ID4);
            }
            // AIC:6.18 WaitFlag on FIX
            {
                wait_flag(PIPE_M, PIPE_FIX, EVENT_ID4);
            }
            // AIC:6.19 L0C->GM/fix on FIX
            {
                set_nd_para(1ULL);
                copy_matrix_cc_to_gm(reinterpret_cast<__gm__ bfloat16_t*>(ring + (static_cast<int64_t>((((group * static_cast<int32_t>(2)) + floor_mod(ti, static_cast<int32_t>(2))) * static_cast<int32_t>(16384))))), reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 32768 + 0)), 0, static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint32_t>(static_cast<int32_t>(64)), static_cast<uint16_t>((((static_cast<uint32_t>(static_cast<int32_t>(128)) + 15u) / 16u) * 16u)), 0, QuantMode_t::F322BF16, 0, false, true);
            }
            // AIC:6.20 SetFlag on FIX
            {
                ffts_cross_core_sync(PIPE_FIX, 0x21u);
            }
            // AIC:6.21 SetFlag on FIX
            {
                set_flag(PIPE_FIX, PIPE_M, EVENT_ID4);
            }
        }
        // AIC:7 WaitFlag on M
        {
            wait_flag(PIPE_FIX, PIPE_M, EVENT_ID4);
        }
        if ((c_my >= static_cast<int32_t>(2))) {
            // AIC:8.yes.0 WaitFlag on FIX
            {
                wait_flag_dev(1);
            }
        }
        if ((c_my >= static_cast<int32_t>(1))) {
            // AIC:9.yes.0 WaitFlag on FIX
            {
                wait_flag_dev(1);
            }
        }
    }
    if ASCEND_IS_AIV {
        set_mask_norm();
        const int32_t block = GetBlockIdx();
        const int32_t sub = GetSubBlockIdx();
        const int32_t group = block / 2;
        const int32_t rank = 0;
        // AIV:0 Bind on S
        float inv_hc = (1.0f / static_cast<float>(HC));
        // AIV:1 Bind on S
        int32_t v_mtiles = floor_div(((M + static_cast<int32_t>(128)) - static_cast<int32_t>(1)), static_cast<int32_t>(128));
        // AIV:2 Bind on S
        int32_t v_ntiles = floor_div(((WIDTH + static_cast<int32_t>(64)) - static_cast<int32_t>(1)), static_cast<int32_t>(64));
        // AIV:3 Bind on S
        int32_t v_total = (v_mtiles * v_ntiles);
        // AIV:4 Bind on S
        int32_t v_my = scalar_max(static_cast<int32_t>(0), floor_div((((v_total - group) + static_cast<int32_t>(24)) - static_cast<int32_t>(1)), static_cast<int32_t>(24)));
        const int32_t _stop_0 = v_my;
        const int32_t _step_0 = static_cast<int32_t>(1);
        for (int32_t ti = static_cast<int32_t>(0); (_step_0 > 0 ? ti < _stop_0 : ti > _stop_0); ti += _step_0) {
            // AIV:5.0 Bind on S
            int32_t v_tid = (group + (ti * static_cast<int32_t>(24)));
            // AIV:5.1 Bind on S
            int32_t v_mt = scalar_min((v_mtiles - static_cast<int32_t>(1)), floor_div(v_tid, v_ntiles));
            // AIV:5.2 Bind on S
            int32_t v_nt = floor_mod(v_tid, v_ntiles);
            // AIV:5.3 Bind on S
            int32_t v_m0 = ((v_mt * static_cast<int32_t>(128)) + (sub * static_cast<int32_t>(64)));
            // AIV:5.4 Bind on S
            int32_t v_n0 = (v_nt * static_cast<int32_t>(64));
            // AIV:5.5 Bind on S
            int32_t v_mact = scalar_max(static_cast<int32_t>(0), scalar_min(static_cast<int32_t>(64), (M - v_m0)));
            // AIV:5.6 Bind on S
            int32_t v_nact = scalar_max(static_cast<int32_t>(1), scalar_min(static_cast<int32_t>(64), (WIDTH - v_n0)));
            // AIV:5.7 WaitFlag on MTE2
            {
                wait_flag_dev(0);
            }
            // AIV:5.8 GM->UB/plain on MTE2
            {
                copy_gm_to_ubuf(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(ring + (static_cast<int64_t>(((((group * static_cast<int32_t>(2)) + floor_mod(ti, static_cast<int32_t>(2))) * static_cast<int32_t>(16384)) + ((sub * static_cast<int32_t>(64)) * static_cast<int32_t>(128)))))), 0, 1, 256, 0, 0);
            }
            // AIV:5.9 SetFlag on MTE2
            {
                ffts_cross_core_sync(PIPE_MTE2, 0x121u);
            }
            if ((v_mact > static_cast<int32_t>(0))) {
                // AIV:5.10.yes.0 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:5.10.yes.1 WaitFlag on V
                {
                    wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                if ((v_n0 < RANK)) {
                    // AIV:5.10.yes.2.yes.0 Vector/cast on V
                    {
                        __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        __ubuf__ bfloat16_t* _src = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                        set_vector_mask(0x0ULL, 0xFFFFFFFFFFFFFFFFULL);
                        vconv_bf162f32(_dst + (0), _src + (0), 64, 1, 1, 8, 4);
                    }
                    // AIV:5.10.yes.2.yes.1 Barrier on V
                    {
                        pipe_barrier(PIPE_V);
                    }
                    // AIV:5.10.yes.2.yes.2 Vector/mul on V
                    {
                        __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(81920 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        vmuls(_dst + (0), _src + (0), static_cast<float>(inv_hc), 64, 1, 1, 8, 8);
                    }
                    // AIV:5.10.yes.2.yes.3 Barrier on V
                    {
                        pipe_barrier(PIPE_V);
                    }
                    // AIV:5.10.yes.2.yes.4 Vector/neg on V
                    {
                        __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(81920 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        vmuls(_dst + (0), _src + (0), static_cast<float>(-1.0f), 64, 1, 1, 8, 8);
                    }
                    // AIV:5.10.yes.2.yes.5 Barrier on V
                    {
                        pipe_barrier(PIPE_V);
                    }
                    // AIV:5.10.yes.2.yes.6 Vector/exp on V
                    {
                        __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        vexp(_dst + (0), _src + (0), 64, 1, 1, 8, 8);
                    }
                    // AIV:5.10.yes.2.yes.7 Barrier on V
                    {
                        pipe_barrier(PIPE_V);
                    }
                    // AIV:5.10.yes.2.yes.8 Vector/add on V
                    {
                        __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        vadds(_dst + (0), _src + (0), static_cast<float>(1.0f), 64, 1, 1, 8, 8);
                    }
                    // AIV:5.10.yes.2.yes.9 Barrier on V
                    {
                        pipe_barrier(PIPE_V);
                    }
                    // AIV:5.10.yes.2.yes.10 Vector/div on V
                    {
                        __ubuf__ float* _dst = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(147456 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        __ubuf__ float* _s0 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(81920 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        __ubuf__ float* _s1 = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        vdiv(_dst + (0), _s0 + (0), _s1 + (0), 64, 1, 1, 1, 8, 8, 8);
                    }
                    // AIV:5.10.yes.2.yes.11 Barrier on V
                    {
                        pipe_barrier(PIPE_V);
                    }
                    // AIV:5.10.yes.2.yes.12 Vector/cast on V
                    {
                        __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(8192 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
                        __ubuf__ float* _src = reinterpret_cast<__ubuf__ float*>(static_cast<uintptr_t>(147456 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        vconv_f322bf16r(_dst + (0), _src + (0), 64, 1, 1, 4, 8);
                    }
                    // AIV:5.10.yes.2.yes.13 SetFlag on V
                    {
                        set_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                    }
                    // AIV:5.10.yes.2.yes.14 WaitFlag on MTE3
                    {
                        wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                    }
                    // AIV:5.10.yes.2.yes.15 UB->GM/pad on MTE3
                    {
                        copy_ubuf_to_gm_align_b16(reinterpret_cast<__gm__ bfloat16_t*>(O + (static_cast<int64_t>((((static_cast<int64_t>(v_m0) * static_cast<int64_t>(N)) + static_cast<int64_t>(v_n0)) * static_cast<int32_t>(2))))), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(8192 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0)), 0, static_cast<uint16_t>(static_cast<int64_t>(v_mact)), static_cast<uint32_t>((static_cast<int64_t>(v_nact) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>((4 - ((static_cast<int64_t>(v_nact) * 2) + 31) / 32)), static_cast<uint32_t>(((static_cast<int64_t>(N) - static_cast<int64_t>(v_nact)) * 2)));
                    }
                    // AIV:5.10.yes.2.yes.16 SetFlag on MTE3
                    {
                        set_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
                    }
                    // AIV:5.10.yes.2.yes.17 WaitFlag on V
                    {
                        wait_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
                    }
                } else {
                    // AIV:5.10.yes.2.no.0 SetFlag on V
                    {
                        set_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                    }
                    // AIV:5.10.yes.2.no.1 WaitFlag on MTE3
                    {
                        wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                    }
                    // AIV:5.10.yes.2.no.2 UB->GM/pad on MTE3
                    {
                        copy_ubuf_to_gm_align_b16(reinterpret_cast<__gm__ bfloat16_t*>(O + (static_cast<int64_t>((((static_cast<int64_t>(v_m0) * static_cast<int64_t>(N)) + static_cast<int64_t>(v_n0)) * static_cast<int32_t>(2))))), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0)), 0, static_cast<uint16_t>(static_cast<int64_t>(v_mact)), static_cast<uint32_t>((static_cast<int64_t>(v_nact) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>((4 - ((static_cast<int64_t>(v_nact) * 2) + 31) / 32)), static_cast<uint32_t>(((static_cast<int64_t>(N) - static_cast<int64_t>(v_nact)) * 2)));
                    }
                    // AIV:5.10.yes.2.no.3 SetFlag on MTE3
                    {
                        set_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
                    }
                    // AIV:5.10.yes.2.no.4 WaitFlag on V
                    {
                        wait_flag(PIPE_MTE3, PIPE_V, EVENT_ID0);
                    }
                }
            } else {
                // AIV:5.10.no.0 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:5.10.no.1 WaitFlag on V
                {
                    wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
            }
            // AIV:5.11 SetFlag on V
            {
                set_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
            }
            // AIV:5.12 WaitFlag on MTE2
            {
                wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID0);
            }
        }
        set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
    }
    pipe_barrier(PIPE_ALL);
    set_ffts_base_addr(0ULL);
}

extern "C" bool check_hc_down_silu_mix_bm128_bn64_kl1_256_kl0_128_scalars(int32_t M, int32_t K, int32_t N, int32_t RANK, int32_t WIDTH, int64_t SX, int64_t SW, int32_t HC) {
    return M >= static_cast<int32_t>(1) && M <= static_cast<int32_t>(8192) && K >= static_cast<int32_t>(256) && K <= static_cast<int32_t>(65535) && (K % static_cast<int32_t>(256) == 0) && N >= static_cast<int32_t>(64) && N <= static_cast<int32_t>(8192) && RANK >= static_cast<int32_t>(64) && RANK <= static_cast<int32_t>(8192) && (RANK % static_cast<int32_t>(64) == 0) && WIDTH >= static_cast<int32_t>(1) && WIDTH <= static_cast<int32_t>(8192) && SX >= static_cast<int64_t>(256LL) && SX <= static_cast<int64_t>(65535LL) && SW >= static_cast<int64_t>(256LL) && SW <= static_cast<int64_t>(65535LL) && HC >= static_cast<int32_t>(1) && HC <= static_cast<int32_t>(65536);
}

extern "C" void launch_hc_down_silu_mix_bm128_bn64_kl1_256_kl0_128(int32_t M, int32_t K, int32_t N, int32_t RANK, int32_t WIDTH, int64_t SX, int64_t SW, int32_t HC, void* X, void* W, void* O, void* ring, uint32_t block_dim, void* stream) {
    if (block_dim != 24) return;
    if (!check_hc_down_silu_mix_bm128_bn64_kl1_256_kl0_128_scalars(M, K, N, RANK, WIDTH, SX, SW, HC)) return;
    void* _cake_ffts = nullptr;
    if (aclrtGetHardwareSyncAddr(&_cake_ffts) != ACL_SUCCESS) return;
    hc_down_silu_mix_bm128_bn64_kl1_256_kl0_128<<<block_dim, nullptr, stream>>>(M, K, N, RANK, WIDTH, SX, SW, HC, static_cast<uint8_t*>(X), static_cast<uint8_t*>(W), static_cast<uint8_t*>(O), static_cast<uint8_t*>(ring), reinterpret_cast<uint64_t>(_cake_ffts));
}

extern "C" bool check_launch_hc_down_silu_mix_bm128_bn64_kl1_256_kl0_128(int32_t M, int32_t K, int32_t N, int32_t RANK, int32_t WIDTH, int64_t SX, int64_t SW, int32_t HC, void* X, uint64_t X_bytes, void* W, uint64_t W_bytes, void* O, uint64_t O_bytes, void* ring, uint64_t ring_bytes, uint32_t block_dim, void* stream) {
    if (block_dim != 24) return false;
    if (!check_hc_down_silu_mix_bm128_bn64_kl1_256_kl0_128_scalars(M, K, N, RANK, WIDTH, SX, SW, HC)) return false;
    uint64_t _req_X = 8589934592ULL;
    uintptr_t _ptr_X = reinterpret_cast<uintptr_t>(X);
    if (!_ptr_X || _ptr_X % 32 || X_bytes < _req_X || _req_X > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_X < X_bytes) return false;
    uint64_t _req_W = 8589934592ULL;
    uintptr_t _ptr_W = reinterpret_cast<uintptr_t>(W);
    if (!_ptr_W || _ptr_W % 32 || W_bytes < _req_W || _req_W > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_W < W_bytes) return false;
    uint64_t _req_O = 2147483648ULL;
    uintptr_t _ptr_O = reinterpret_cast<uintptr_t>(O);
    if (!_ptr_O || _ptr_O % 32 || O_bytes < _req_O || _req_O > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_O < O_bytes) return false;
    uint64_t _req_ring = 786432ULL;
    uintptr_t _ptr_ring = reinterpret_cast<uintptr_t>(ring);
    if (!_ptr_ring || _ptr_ring % 32 || ring_bytes < _req_ring || _req_ring > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_ring < ring_bytes) return false;
    if (_ptr_X <= _ptr_O ? _ptr_O - _ptr_X < _req_X : _ptr_X - _ptr_O < _req_O) return false;
    if (_ptr_X <= _ptr_ring ? _ptr_ring - _ptr_X < _req_X : _ptr_X - _ptr_ring < _req_ring) return false;
    if (_ptr_W <= _ptr_O ? _ptr_O - _ptr_W < _req_W : _ptr_W - _ptr_O < _req_O) return false;
    if (_ptr_W <= _ptr_ring ? _ptr_ring - _ptr_W < _req_W : _ptr_W - _ptr_ring < _req_ring) return false;
    if (_ptr_O <= _ptr_ring ? _ptr_ring - _ptr_O < _req_O : _ptr_O - _ptr_ring < _req_ring) return false;
    return true;
}
extern "C" bool launch_checked_hc_down_silu_mix_bm128_bn64_kl1_256_kl0_128(int32_t M, int32_t K, int32_t N, int32_t RANK, int32_t WIDTH, int64_t SX, int64_t SW, int32_t HC, void* X, uint64_t X_bytes, void* W, uint64_t W_bytes, void* O, uint64_t O_bytes, void* ring, uint64_t ring_bytes, uint32_t block_dim, void* stream) {
    if (!check_launch_hc_down_silu_mix_bm128_bn64_kl1_256_kl0_128(M, K, N, RANK, WIDTH, SX, SW, HC, X, X_bytes, W, W_bytes, O, O_bytes, ring, ring_bytes, block_dim, stream)) return false;
    void* _cake_ffts = nullptr;
    if (aclrtGetHardwareSyncAddr(&_cake_ffts) != ACL_SUCCESS) return false;
    hc_down_silu_mix_bm128_bn64_kl1_256_kl0_128<<<block_dim, nullptr, stream>>>(M, K, N, RANK, WIDTH, SX, SW, HC, static_cast<uint8_t*>(X), static_cast<uint8_t*>(W), static_cast<uint8_t*>(O), static_cast<uint8_t*>(ring), reinterpret_cast<uint64_t>(_cake_ffts));
    return true;
}
