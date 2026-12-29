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
// Auto-generated standalone Ascend 910C Bare-CCE kernel for hc_down_silu (aic_wreuse256x128_sk4).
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

extern "C" __global__ __cube__ __aicore__ void hc_down_silu_aic_wreuse256x128_sk4(int32_t M, int32_t K, int32_t OUT_STRIDE, int32_t WIDTH, int64_t SX, int64_t SW, GM_ADDR X, GM_ADDR W, GM_ADDR OUT) {
    using namespace AscendC;
    KERNEL_TASK_TYPE_DEFAULT(KERNEL_TYPE_AIC_ONLY);
#if defined(__CCE_AICORE__) && !defined(__DAV_C220_CUBE__) && !(defined(__CCE_AICORE_ENABLE_MIX__) && __CCE_AICORE__ == 220)
#error "Pure-AIC dav-2201-bare kernel 'hc_down_silu_aic_wreuse256x128_sk4' requires --cce-aicore-arch=dav-c220-cube (or --npu-arch=dav-2201)"
#endif
    if ASCEND_IS_AIC {
        const int32_t block = GetBlockIdx();
        const int32_t sub = 0;
        const int32_t group = block;
        const int32_t rank = 0;
        // AIC:0 Bind on S
        int32_t w_mtiles = floor_div(M, static_cast<int32_t>(256));
        // AIC:1 Bind on S
        int32_t w_ntiles = floor_div(((WIDTH + static_cast<int32_t>(128)) - static_cast<int32_t>(1)), static_cast<int32_t>(128));
        // AIC:2 Bind on S
        int32_t w_mntiles = (w_mtiles * w_ntiles);
        // AIC:3 Bind on S
        int32_t w_total = (w_mntiles * static_cast<int32_t>(4));
        // AIC:4 Bind on S
        int32_t w_kpanels = floor_div(floor_div(K, static_cast<int32_t>(256)), static_cast<int32_t>(4));
        // AIC:5 Bind on S
        int32_t w_my = scalar_max(static_cast<int32_t>(0), floor_div((((w_total - group) + static_cast<int32_t>(24)) - static_cast<int32_t>(1)), static_cast<int32_t>(24)));
        // AIC:6 SetFlag on FIX
        {
            set_flag(PIPE_FIX, PIPE_M, EVENT_ID6);
        }
        const int32_t _stop_0 = w_my;
        const int32_t _step_0 = static_cast<int32_t>(1);
        for (int32_t ti = static_cast<int32_t>(0); (_step_0 > 0 ? ti < _stop_0 : ti > _stop_0); ti += _step_0) {
            // AIC:7.0 Bind on S
            int32_t w_tid = (group + (ti * static_cast<int32_t>(24)));
            // AIC:7.1 Bind on S
            int32_t w_mnid = scalar_min((w_mntiles - static_cast<int32_t>(1)), floor_div(w_tid, static_cast<int32_t>(4)));
            // AIC:7.2 Bind on S
            int32_t w_sp = floor_mod(w_tid, static_cast<int32_t>(4));
            // AIC:7.3 Bind on S
            int32_t w_mt = scalar_min((w_mtiles - static_cast<int32_t>(1)), floor_div(w_mnid, w_ntiles));
            // AIC:7.4 Bind on S
            int32_t w_nt = floor_mod(w_mnid, w_ntiles);
            // AIC:7.5 Bind on S
            int32_t w_m0 = (w_mt * static_cast<int32_t>(256));
            // AIC:7.6 Bind on S
            int32_t w_n0 = (w_nt * static_cast<int32_t>(128));
            // AIC:7.7 Bind on S
            int32_t w_nact = scalar_max(static_cast<int32_t>(1), scalar_min(static_cast<int32_t>(128), (WIDTH - w_n0)));
            // AIC:7.8 Bind on S
            int32_t w_nfix = scalar_min(static_cast<int32_t>(128), (floor_div((w_nact + static_cast<int32_t>(15)), static_cast<int32_t>(16)) * static_cast<int32_t>(16)));
            // AIC:7.9 Bind on S
            int32_t w_ksp = (w_sp * w_kpanels);
            // AIC:7.10 Bind on S
            int32_t w_gb = (ti * (w_kpanels + static_cast<int32_t>(2)));
            // AIC:7.11 Bind on S
            int32_t w_l0b = (ti * ((w_kpanels * static_cast<int32_t>(4)) + static_cast<int32_t>(4)));
            // AIC:7.12 WaitFlag on M
            {
                wait_flag(PIPE_FIX, PIPE_M, EVENT_ID6);
            }
            // AIC:7.13 SetFlag on M
            {
                set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
            }
            // AIC:7.14 SetFlag on M
            {
                set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
            }
            // AIC:7.15 SetFlag on M
            {
                set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
            }
            // AIC:7.16 SetFlag on M
            {
                set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
            }
            // AIC:7.17 Bind on S
            int32_t w_pairs = floor_div(w_kpanels, static_cast<int32_t>(2));
            // AIC:7.18 Bind on S
            int32_t w_odd = floor_mod(w_kpanels, static_cast<int32_t>(2));
            if ((w_pairs > static_cast<int32_t>(0))) {
                // AIC:7.19.yes.0 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(w_m0) * SX) + (static_cast<int64_t>((w_ksp + static_cast<int32_t>(0))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                }
                // AIC:7.19.yes.1 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>((w_m0 + static_cast<int32_t>(128))) * SX) + (static_cast<int64_t>((w_ksp + static_cast<int32_t>(0))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                }
                // AIC:7.19.yes.2 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(w_n0) * SW) + (static_cast<int64_t>((w_ksp + static_cast<int32_t>(0))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(w_nact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                }
                // AIC:7.19.yes.3 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                }
                // AIC:7.19.yes.4 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(w_m0) * SX) + (static_cast<int64_t>((w_ksp + static_cast<int32_t>(1))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                }
                // AIC:7.19.yes.5 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>((w_m0 + static_cast<int32_t>(128))) * SX) + (static_cast<int64_t>((w_ksp + static_cast<int32_t>(1))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                }
                // AIC:7.19.yes.6 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(393216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(w_n0) * SW) + (static_cast<int64_t>((w_ksp + static_cast<int32_t>(1))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(w_nact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                }
                // AIC:7.19.yes.7 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID1);
                }
                // AIC:7.19.yes.8 WaitFlag on MTE1
                {
                    wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                }
                // AIC:7.19.yes.9 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:7.19.yes.10 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, 32, 1, 0, false);
                }
                // AIC:7.19.yes.11 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:7.19.yes.12 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.yes.13 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.yes.14 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.yes.15 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.yes.16 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.yes.17 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.yes.18 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:7.19.yes.19 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.yes.20 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, true);
                }
                // AIC:7.19.yes.21 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.yes.22 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.yes.23 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, true);
                }
                // AIC:7.19.yes.24 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.yes.25 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:7.19.yes.26 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                // AIC:7.19.yes.27 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                }
                // AIC:7.19.yes.28 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:7.19.yes.29 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.yes.30 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.yes.31 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.yes.32 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.yes.33 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.yes.34 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.yes.35 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:7.19.yes.36 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.yes.37 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                }
                // AIC:7.19.yes.38 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.yes.39 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.yes.40 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                }
                // AIC:7.19.yes.41 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.yes.42 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                // AIC:7.19.yes.43 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:7.19.yes.44 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                }
                // AIC:7.19.yes.45 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:7.19.yes.46 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.yes.47 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.yes.48 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.yes.49 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.yes.50 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.yes.51 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.yes.52 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:7.19.yes.53 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.yes.54 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                }
                // AIC:7.19.yes.55 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.yes.56 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.yes.57 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                }
                // AIC:7.19.yes.58 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.yes.59 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:7.19.yes.60 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                // AIC:7.19.yes.61 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                }
                // AIC:7.19.yes.62 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:7.19.yes.63 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.yes.64 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.yes.65 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.yes.66 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.yes.67 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.yes.68 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.yes.69 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                }
                // AIC:7.19.yes.70 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:7.19.yes.71 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.yes.72 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                }
                // AIC:7.19.yes.73 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.yes.74 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.yes.75 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                }
                // AIC:7.19.yes.76 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.yes.77 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                const int32_t _stop_1 = w_pairs;
                const int32_t _step_1 = static_cast<int32_t>(1);
                for (int32_t pp_w = static_cast<int32_t>(1); (_step_1 > 0 ? pp_w < _stop_1 : pp_w > _stop_1); pp_w += _step_1) {
                    // AIC:7.19.yes.78.0 Bind on S
                    int32_t pe_w = (pp_w * static_cast<int32_t>(2));
                    // AIC:7.19.yes.78.1 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                    // AIC:7.19.yes.78.2 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(w_m0) * SX) + (static_cast<int64_t>((w_ksp + pe_w)) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                    }
                    // AIC:7.19.yes.78.3 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>((w_m0 + static_cast<int32_t>(128))) * SX) + (static_cast<int64_t>((w_ksp + pe_w)) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                    }
                    // AIC:7.19.yes.78.4 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(w_n0) * SW) + (static_cast<int64_t>((w_ksp + pe_w)) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(w_nact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                    }
                    // AIC:7.19.yes.78.5 SetFlag on MTE2
                    {
                        set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                    }
                    // AIC:7.19.yes.78.6 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID1);
                    }
                    // AIC:7.19.yes.78.7 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.8 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(393216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.78.9 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.10 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.11 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.12 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.13 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.14 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.15 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.16 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.17 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.18 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.19 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.20 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.21 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.22 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.23 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.24 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.78.25 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(393216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.78.26 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.78.27 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.28 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.29 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.30 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.31 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.32 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.33 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.78.34 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.35 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.36 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.37 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.38 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.39 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.40 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.78.41 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.42 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(393216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.78.43 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.44 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.45 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.46 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.47 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.48 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.49 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.50 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.51 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.52 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.53 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.54 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.55 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.56 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.57 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.58 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.78.59 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(393216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.78.60 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.78.61 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.62 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.63 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.64 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.65 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.66 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.67 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                    // AIC:7.19.yes.78.68 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.78.69 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.70 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.71 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.72 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.73 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.74 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.75 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.78.76 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                    // AIC:7.19.yes.78.77 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(w_m0) * SX) + (static_cast<int64_t>((w_ksp + (pe_w + static_cast<int32_t>(1)))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                    }
                    // AIC:7.19.yes.78.78 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>((w_m0 + static_cast<int32_t>(128))) * SX) + (static_cast<int64_t>((w_ksp + (pe_w + static_cast<int32_t>(1)))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                    }
                    // AIC:7.19.yes.78.79 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(393216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(w_n0) * SW) + (static_cast<int64_t>((w_ksp + (pe_w + static_cast<int32_t>(1)))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(w_nact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                    }
                    // AIC:7.19.yes.78.80 SetFlag on MTE2
                    {
                        set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID1);
                    }
                    // AIC:7.19.yes.78.81 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                    }
                    // AIC:7.19.yes.78.82 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.83 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.78.84 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.85 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.86 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.87 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.88 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.89 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.90 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.91 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.92 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.93 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.94 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.95 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.96 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.97 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.98 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.99 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.78.100 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.78.101 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.78.102 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.103 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.104 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.105 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.106 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.107 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.108 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.78.109 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.110 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.111 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.112 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.113 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.114 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.115 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.78.116 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.117 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.78.118 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.119 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.120 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.121 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.122 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.123 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.124 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.125 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.126 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.127 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.128 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.129 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.130 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.131 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.132 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.78.133 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.78.134 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.78.135 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.78.136 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.137 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.138 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.139 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.140 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.78.141 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.142 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                    // AIC:7.19.yes.78.143 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.78.144 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.145 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.146 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.78.147 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.148 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.78.149 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.78.150 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                }
                if ((w_odd > static_cast<int32_t>(0))) {
                    // AIC:7.19.yes.79.yes.0 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                    // AIC:7.19.yes.79.yes.1 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(w_m0) * SX) + (static_cast<int64_t>((w_ksp + (w_pairs * static_cast<int32_t>(2)))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                    }
                    // AIC:7.19.yes.79.yes.2 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>((w_m0 + static_cast<int32_t>(128))) * SX) + (static_cast<int64_t>((w_ksp + (w_pairs * static_cast<int32_t>(2)))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                    }
                    // AIC:7.19.yes.79.yes.3 GM->L1/pack on MTE2
                    {
                        copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(w_n0) * SW) + (static_cast<int64_t>((w_ksp + (w_pairs * static_cast<int32_t>(2)))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(w_nact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                    }
                    // AIC:7.19.yes.79.yes.4 SetFlag on MTE2
                    {
                        set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                    }
                    // AIC:7.19.yes.79.yes.5 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID1);
                    }
                    // AIC:7.19.yes.79.yes.6 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.7 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(393216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.79.yes.8 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.9 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.10 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.11 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.12 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.13 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.14 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.15 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.16 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.17 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.18 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.19 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.20 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.21 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.22 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.23 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.24 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(393216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.79.yes.25 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.26 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.27 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.28 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.29 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.30 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.31 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.32 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.33 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.34 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.35 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.36 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.37 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.38 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.39 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.40 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.41 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(393216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.79.yes.42 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.43 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.44 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.45 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.46 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.47 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.48 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.49 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.50 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.51 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.52 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.53 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.54 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.55 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.56 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.57 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.58 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(393216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.79.yes.59 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.60 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.61 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.62 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.63 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.64 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.65 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.66 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                    // AIC:7.19.yes.79.yes.67 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.68 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.69 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.70 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.71 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.72 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.73 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.74 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.75 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                    // AIC:7.19.yes.79.yes.76 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                    }
                    // AIC:7.19.yes.79.yes.77 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.78 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.79.yes.79 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.80 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.81 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.82 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.83 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.84 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.85 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.86 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.87 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.88 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.89 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.90 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.91 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.92 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.93 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.94 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.95 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.79.yes.96 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.97 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.98 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.99 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.100 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.101 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.102 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.103 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.104 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.105 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.106 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.107 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.108 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.109 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.110 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.111 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.112 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.79.yes.113 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.114 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.115 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.116 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.117 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.118 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.119 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.120 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.121 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.122 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.123 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.124 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.125 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.126 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.127 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.yes.128 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.129 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.79.yes.130 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.131 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.132 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.133 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.134 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.135 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.yes.136 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.137 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                    // AIC:7.19.yes.79.yes.138 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.139 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.140 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.141 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.yes.142 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.143 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.yes.144 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.yes.145 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.yes.146 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                } else {
                    // AIC:7.19.yes.79.no.0 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                    }
                    // AIC:7.19.yes.79.no.1 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID1);
                    }
                    // AIC:7.19.yes.79.no.2 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.no.3 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(393216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.79.no.4 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.no.5 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.6 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.no.7 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.8 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.9 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.no.10 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.11 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.no.12 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.13 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.no.14 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.15 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.16 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.no.17 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.18 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.no.19 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.no.20 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(393216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.79.no.21 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.no.22 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.23 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.no.24 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.25 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.26 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.no.27 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.28 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.no.29 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.30 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.no.31 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.32 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.33 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.no.34 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.35 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.no.36 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.no.37 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(393216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.79.no.38 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.no.39 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.40 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.no.41 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.42 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.43 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.no.44 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.45 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.no.46 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.47 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.no.48 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.49 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.50 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.no.51 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.52 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                    }
                    // AIC:7.19.yes.79.no.53 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.no.54 L1->L0B/load on MTE1
                    {
                        load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(393216 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                    }
                    // AIC:7.19.yes.79.no.55 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.no.56 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.57 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(262144 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.no.58 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.59 WaitFlag on MTE1
                    {
                        wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.60 L1->L0A/load on MTE1
                    {
                        {
                            __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                            __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(327680 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                            #pragma clang loop unroll(disable)
                            for (uint32_t _li = 0; _li < 8u; ++_li) {
                                load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                            }
                        }
                    }
                    // AIC:7.19.yes.79.no.61 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.62 SetFlag on MTE1
                    {
                        set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                    // AIC:7.19.yes.79.no.63 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.no.64 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.65 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.no.66 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                    }
                    // AIC:7.19.yes.79.no.67 WaitFlag on M
                    {
                        wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.68 Mmad/bf16 on M
                    {
                        mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                    }
                    // AIC:7.19.yes.79.no.69 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                    }
                    // AIC:7.19.yes.79.no.70 SetFlag on M
                    {
                        set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                    }
                    // AIC:7.19.yes.79.no.71 WaitFlag on MTE2
                    {
                        wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID1);
                    }
                }
            } else {
                // AIC:7.19.no.0 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>(w_m0) * SX) + (static_cast<int64_t>((w_ksp + static_cast<int32_t>(0))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                }
                // AIC:7.19.no.1 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(X + (static_cast<int64_t>((((static_cast<int64_t>((w_m0 + static_cast<int32_t>(128))) * SX) + (static_cast<int64_t>((w_ksp + static_cast<int32_t>(0))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SX), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                }
                // AIC:7.19.no.2 GM->L1/pack on MTE2
                {
                    copy_gm_to_cbuf_multi_nd2nz_b16(reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(W + (static_cast<int64_t>((((static_cast<int64_t>(w_n0) * SW) + (static_cast<int64_t>((w_ksp + static_cast<int32_t>(0))) * static_cast<int32_t>(256))) * static_cast<int32_t>(2))))), 0, 1, static_cast<uint16_t>(w_nact), static_cast<uint16_t>(static_cast<int32_t>(256)), 0, static_cast<uint16_t>(SW), static_cast<uint16_t>(static_cast<int32_t>(128)), 1, 0);
                }
                // AIC:7.19.no.3 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                }
                // AIC:7.19.no.4 WaitFlag on MTE1
                {
                    wait_flag(PIPE_MTE2, PIPE_MTE1, EVENT_ID0);
                }
                // AIC:7.19.no.5 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:7.19.no.6 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, 32, 1, 0, false);
                }
                // AIC:7.19.no.7 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:7.19.no.8 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.no.9 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.no.10 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.no.11 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.no.12 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.no.13 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.no.14 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:7.19.no.15 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.no.16 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, true);
                }
                // AIC:7.19.no.17 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.no.18 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.no.19 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, true);
                }
                // AIC:7.19.no.20 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.no.21 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:7.19.no.22 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                // AIC:7.19.no.23 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                }
                // AIC:7.19.no.24 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:7.19.no.25 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.no.26 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.no.27 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.no.28 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.no.29 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(64))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.no.30 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.no.31 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:7.19.no.32 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.no.33 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                }
                // AIC:7.19.no.34 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.no.35 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.no.36 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                }
                // AIC:7.19.no.37 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.no.38 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                // AIC:7.19.no.39 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:7.19.no.40 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                }
                // AIC:7.19.no.41 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:7.19.no.42 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.no.43 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.no.44 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.no.45 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.no.46 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(128))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.no.47 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.no.48 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID2);
                }
                // AIC:7.19.no.49 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.no.50 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                }
                // AIC:7.19.no.51 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.no.52 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.no.53 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                }
                // AIC:7.19.no.54 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.no.55 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
                }
                // AIC:7.19.no.56 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                // AIC:7.19.no.57 L1->L0B/load on MTE1
                {
                    load_cbuf_to_cb(reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(131072 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8)), 0, 32, 1, 0, false);
                }
                // AIC:7.19.no.58 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:7.19.no.59 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.no.60 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.no.61 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.no.62 WaitFlag on MTE1
                {
                    wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.no.63 L1->L0A/load on MTE1
                {
                    {
                        __ca__ bfloat16_t* _ld_dst = reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0));
                        __cbuf__ bfloat16_t* _ld_src = reinterpret_cast<__cbuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + (((static_cast<int64_t>(static_cast<int32_t>(192))) / 16) * 8 + ((static_cast<int64_t>(static_cast<int32_t>(0))) / 16)) * 256 * 16 / 8));
                        #pragma clang loop unroll(disable)
                        for (uint32_t _li = 0; _li < 8u; ++_li) {
                            load_cbuf_to_ca(_ld_dst + _li * 1024u, _ld_src + _li * 256u, 0, 4, 8, 0, false);
                        }
                    }
                }
                // AIC:7.19.no.64 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.no.65 SetFlag on MTE1
                {
                    set_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                }
                // AIC:7.19.no.66 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID3);
                }
                // AIC:7.19.no.67 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID4);
                }
                // AIC:7.19.no.68 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                }
                // AIC:7.19.no.69 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
                }
                // AIC:7.19.no.70 WaitFlag on M
                {
                    wait_flag(PIPE_MTE1, PIPE_M, EVENT_ID5);
                }
                // AIC:7.19.no.71 Mmad/bf16 on M
                {
                    mad(reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), reinterpret_cast<__ca__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), reinterpret_cast<__cb__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(1)) * 16384 + 0)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(64)), static_cast<uint16_t>(static_cast<int32_t>(128)), 0, false, false, false);
                }
                // AIC:7.19.no.72 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
                }
                // AIC:7.19.no.73 SetFlag on M
                {
                    set_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
                }
                // AIC:7.19.no.74 WaitFlag on MTE2
                {
                    wait_flag(PIPE_MTE1, PIPE_MTE2, EVENT_ID0);
                }
            }
            // AIC:7.20 WaitFlag on MTE1
            {
                wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID2);
            }
            // AIC:7.21 WaitFlag on MTE1
            {
                wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID3);
            }
            // AIC:7.22 WaitFlag on MTE1
            {
                wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID4);
            }
            // AIC:7.23 WaitFlag on MTE1
            {
                wait_flag(PIPE_M, PIPE_MTE1, EVENT_ID5);
            }
            // AIC:7.24 SetFlag on M
            {
                set_flag(PIPE_M, PIPE_FIX, EVENT_ID6);
            }
            // AIC:7.25 WaitFlag on FIX
            {
                wait_flag(PIPE_M, PIPE_FIX, EVENT_ID6);
            }
            // AIC:7.26 L0C->GM/fix on FIX
            {
                set_nd_para(1ULL);
                copy_matrix_cc_to_gm(reinterpret_cast<__gm__ float*>(OUT + (static_cast<int64_t>((((((static_cast<int64_t>(w_sp) * static_cast<int64_t>(M)) + static_cast<int64_t>(w_m0)) * static_cast<int64_t>(OUT_STRIDE)) + static_cast<int64_t>(w_n0)) * static_cast<int32_t>(4))))), reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint32_t>(OUT_STRIDE), static_cast<uint16_t>((((static_cast<uint32_t>(static_cast<int32_t>(128)) + 15u) / 16u) * 16u)), 0, NoQuant, 0, false, true);
            }
            // AIC:7.27 L0C->GM/fix on FIX
            {
                set_nd_para(1ULL);
                copy_matrix_cc_to_gm(reinterpret_cast<__gm__ float*>(OUT + (static_cast<int64_t>(((((((static_cast<int64_t>(w_sp) * static_cast<int64_t>(M)) + static_cast<int64_t>(w_m0)) + static_cast<int32_t>(128)) * static_cast<int64_t>(OUT_STRIDE)) + static_cast<int64_t>(w_n0)) * static_cast<int32_t>(4))))), reinterpret_cast<__cc__ float*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 65536 + 0)), 0, static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint16_t>(static_cast<int32_t>(128)), static_cast<uint32_t>(OUT_STRIDE), static_cast<uint16_t>((((static_cast<uint32_t>(static_cast<int32_t>(128)) + 15u) / 16u) * 16u)), 0, NoQuant, 0, false, true);
            }
            // AIC:7.28 SetFlag on FIX
            {
                set_flag(PIPE_FIX, PIPE_M, EVENT_ID6);
            }
        }
        // AIC:8 WaitFlag on M
        {
            wait_flag(PIPE_FIX, PIPE_M, EVENT_ID6);
        }
    }
}

extern "C" bool check_hc_down_silu_aic_wreuse256x128_sk4_scalars(int32_t M, int32_t K, int32_t OUT_STRIDE, int32_t WIDTH, int64_t SX, int64_t SW) {
    return M >= static_cast<int32_t>(256) && M <= static_cast<int32_t>(8192) && (M % static_cast<int32_t>(256) == 0) && K >= static_cast<int32_t>(1024) && K <= static_cast<int32_t>(65535) && (K % static_cast<int32_t>(1024) == 0) && OUT_STRIDE >= static_cast<int32_t>(16) && OUT_STRIDE <= static_cast<int32_t>(8192) && (OUT_STRIDE % static_cast<int32_t>(16) == 0) && WIDTH >= static_cast<int32_t>(1) && WIDTH <= static_cast<int32_t>(8192) && SX >= static_cast<int64_t>(256LL) && SX <= static_cast<int64_t>(65535LL) && SW >= static_cast<int64_t>(256LL) && SW <= static_cast<int64_t>(65535LL);
}

extern "C" void launch_hc_down_silu_aic_wreuse256x128_sk4(int32_t M, int32_t K, int32_t OUT_STRIDE, int32_t WIDTH, int64_t SX, int64_t SW, void* X, void* W, void* OUT, uint32_t block_dim, void* stream) {
    if (block_dim != 24) return;
    if (!check_hc_down_silu_aic_wreuse256x128_sk4_scalars(M, K, OUT_STRIDE, WIDTH, SX, SW)) return;
    hc_down_silu_aic_wreuse256x128_sk4<<<block_dim, nullptr, stream>>>(M, K, OUT_STRIDE, WIDTH, SX, SW, static_cast<uint8_t*>(X), static_cast<uint8_t*>(W), static_cast<uint8_t*>(OUT));
}

extern "C" bool check_launch_hc_down_silu_aic_wreuse256x128_sk4(int32_t M, int32_t K, int32_t OUT_STRIDE, int32_t WIDTH, int64_t SX, int64_t SW, void* X, uint64_t X_bytes, void* W, uint64_t W_bytes, void* OUT, uint64_t OUT_bytes, uint32_t block_dim, void* stream) {
    if (block_dim != 24) return false;
    if (!check_hc_down_silu_aic_wreuse256x128_sk4_scalars(M, K, OUT_STRIDE, WIDTH, SX, SW)) return false;
    uint64_t _req_X = 8589934592ULL;
    uintptr_t _ptr_X = reinterpret_cast<uintptr_t>(X);
    if (!_ptr_X || _ptr_X % 32 || X_bytes < _req_X || _req_X > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_X < X_bytes) return false;
    uint64_t _req_W = 8589934592ULL;
    uintptr_t _ptr_W = reinterpret_cast<uintptr_t>(W);
    if (!_ptr_W || _ptr_W % 32 || W_bytes < _req_W || _req_W > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_W < W_bytes) return false;
    uint64_t _req_OUT = 4294967296ULL;
    uintptr_t _ptr_OUT = reinterpret_cast<uintptr_t>(OUT);
    if (!_ptr_OUT || _ptr_OUT % 32 || OUT_bytes < _req_OUT || _req_OUT > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_OUT < OUT_bytes) return false;
    if (_ptr_X <= _ptr_OUT ? _ptr_OUT - _ptr_X < _req_X : _ptr_X - _ptr_OUT < _req_OUT) return false;
    if (_ptr_W <= _ptr_OUT ? _ptr_OUT - _ptr_W < _req_W : _ptr_W - _ptr_OUT < _req_OUT) return false;
    return true;
}
extern "C" bool launch_checked_hc_down_silu_aic_wreuse256x128_sk4(int32_t M, int32_t K, int32_t OUT_STRIDE, int32_t WIDTH, int64_t SX, int64_t SW, void* X, uint64_t X_bytes, void* W, uint64_t W_bytes, void* OUT, uint64_t OUT_bytes, uint32_t block_dim, void* stream) {
    if (!check_launch_hc_down_silu_aic_wreuse256x128_sk4(M, K, OUT_STRIDE, WIDTH, SX, SW, X, X_bytes, W, W_bytes, OUT, OUT_bytes, block_dim, stream)) return false;
    hc_down_silu_aic_wreuse256x128_sk4<<<block_dim, nullptr, stream>>>(M, K, OUT_STRIDE, WIDTH, SX, SW, static_cast<uint8_t*>(X), static_cast<uint8_t*>(W), static_cast<uint8_t*>(OUT));
    return true;
}
