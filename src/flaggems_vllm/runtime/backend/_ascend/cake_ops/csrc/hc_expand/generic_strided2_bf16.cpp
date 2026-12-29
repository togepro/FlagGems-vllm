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
// Auto-generated standalone Ascend 910C Bare-CCE kernel for hc_expand (generic_strided2_bf16).
// Target: dav-2201-bare (--cce-aicore-arch=dav-c220-vec), block_dim=48.
// Provenance: FlagEvoCompiler CakeIR commit 9536a52e.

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

extern "C" __global__ __vector__ __aicore__ void hc_generic_strided2_bf16(int32_t M, int32_t H, int32_t N, int32_t stride_m, GM_ADDR x, GM_ADDR out) {
    using namespace AscendC;
    KERNEL_TASK_TYPE_DEFAULT(KERNEL_TYPE_AIV_ONLY);
#if defined(__CCE_AICORE__) && !defined(__DAV_C220_VEC__) && !(defined(__CCE_AICORE_ENABLE_MIX__) && __CCE_AICORE__ == 220)
#error "Pure-AIV dav-2201-bare kernel 'hc_generic_strided2_bf16' requires --cce-aicore-arch=dav-c220-vec (or --npu-arch=dav-2201)"
#endif
    if ASCEND_IS_AIV {
        set_mask_norm();
        const int32_t block = GetBlockIdx();
        const int32_t sub = 0;
        const int32_t group = block;
        const int32_t rank = 0;
        // AIV:0 Bind on S
        int32_t n_chunks = floor_div(((H + static_cast<int32_t>(2048)) - static_cast<int32_t>(1)), static_cast<int32_t>(2048));
        // AIV:1 Vector/fill on V
        {
            __ubuf__ bfloat16_t* _dst = reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0));
            set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
            vector_dup(reinterpret_cast<__ubuf__ uint16_t*>(_dst + (0)), static_cast<uint16_t>(0x0000u), 32, 1, 1, 8, 8);
        }
        // AIV:2 SetFlag on V
        {
            set_flag(PIPE_V, PIPE_MTE2, EVENT_ID1);
        }
        // AIV:3 WaitFlag on MTE2
        {
            wait_flag(PIPE_V, PIPE_MTE2, EVENT_ID1);
        }
        const int32_t _stop_0 = M;
        const int32_t _step_0 = static_cast<int32_t>(48);
        for (int32_t row = block; (_step_0 > 0 ? row < _stop_0 : row > _stop_0); row += _step_0) {
            const int32_t _stop_1 = n_chunks;
            const int32_t _step_1 = static_cast<int32_t>(1);
            for (int32_t cidx = static_cast<int32_t>(0); (_step_1 > 0 ? cidx < _stop_1 : cidx > _stop_1); cidx += _step_1) {
                // AIV:4.0.0 Bind on S
                int32_t col = (cidx * static_cast<int32_t>(2048));
                // AIV:4.0.1 Bind on S
                int32_t clen = scalar_max(static_cast<int32_t>(1), scalar_min(static_cast<int32_t>(2048), (H - col)));
                // AIV:4.0.2 Bind on S
                int32_t raw_len = ((clen * static_cast<int32_t>(2)) - static_cast<int32_t>(1));
                // AIV:4.0.3 GM->UB/pad on MTE2
                {
                    bfloat16_t _pv = static_cast<bfloat16_t>(0.0f);
                    uint16_t _pvb = 0u;
                    __builtin_memcpy(&_pvb, &_pv, 2);
                    set_mov_pad_val(static_cast<uint64_t>(_pvb));
                    copy_gm_to_ubuf_align_b16(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0)), reinterpret_cast<__gm__ bfloat16_t*>(x + (((static_cast<int64_t>(row) * static_cast<int64_t>(stride_m)) + (static_cast<int64_t>((col * static_cast<int32_t>(2))) * 1)) * 16 / 8)), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(raw_len) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>((((32u - (static_cast<uint32_t>((static_cast<int64_t>(raw_len) * 2)) & 31u)) & 31u) / 2u)), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                }
                // AIV:4.0.4 SetFlag on MTE2
                {
                    set_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:4.0.5 WaitFlag on V
                {
                    wait_flag(PIPE_MTE2, PIPE_V, EVENT_ID0);
                }
                // AIV:4.0.6 Vector/extract on V
                {
                    set_mask_count();
                    set_vector_mask(0x0ULL, 4096ULL);
                    vreducev2(reinterpret_cast<__ubuf__ uint16_t*>(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0))), reinterpret_cast<__ubuf__ uint16_t*>(reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(0 + static_cast<int64_t>(static_cast<int32_t>(0)) * 8192 + 0))), reinterpret_cast<__ubuf__ uint16_t*>(0), 1, 1, 1, 8, 0);
                    set_mask_norm();
                    set_vector_mask(0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL);
                }
                // AIV:4.0.7 SetFlag on V
                {
                    set_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                }
                // AIV:4.0.8 WaitFlag on MTE3
                {
                    wait_flag(PIPE_V, PIPE_MTE3, EVENT_ID0);
                }
                const int32_t _stop_2 = N;
                const int32_t _step_2 = static_cast<int32_t>(1);
                for (int32_t k = static_cast<int32_t>(0); (_step_2 > 0 ? k < _stop_2 : k > _stop_2); k += _step_2) {
                    // AIV:4.0.9.0 UB->GM/pad on MTE3
                    {
                        copy_ubuf_to_gm_align_b16(reinterpret_cast<__gm__ bfloat16_t*>(out + (((static_cast<int64_t>(row) * static_cast<int64_t>((N * H))) + (static_cast<int64_t>(k) * static_cast<int64_t>(H)) + (static_cast<int64_t>(col) * 1)) * 16 / 8)), reinterpret_cast<__ubuf__ bfloat16_t*>(static_cast<uintptr_t>(65536 + static_cast<int64_t>(static_cast<int32_t>(0)) * 4096 + 0)), 0, static_cast<uint16_t>(1), static_cast<uint32_t>((static_cast<int64_t>(clen) * 2)), static_cast<uint8_t>(0), static_cast<uint8_t>(0), static_cast<uint32_t>(0), static_cast<uint32_t>(0));
                    }
                }
                // AIV:4.0.10 SetFlag on MTE3
                {
                    set_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
                }
                // AIV:4.0.11 WaitFlag on MTE2
                {
                    wait_flag(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
                }
            }
        }
    }
}

extern "C" bool check_hc_generic_strided2_bf16_scalars(int32_t M, int32_t H, int32_t N, int32_t stride_m) {
    return M >= static_cast<int32_t>(1) && M <= static_cast<int32_t>(8193) && H >= static_cast<int32_t>(1) && H <= static_cast<int32_t>(8192) && N >= static_cast<int32_t>(1) && N <= static_cast<int32_t>(16) && stride_m >= static_cast<int32_t>(1) && stride_m <= static_cast<int32_t>(32768) && static_cast<int64_t>(stride_m) >= static_cast<int64_t>(((static_cast<int32_t>(2) * H) - static_cast<int32_t>(1))) * static_cast<int64_t>(static_cast<int32_t>(1)) && static_cast<int64_t>((N * H)) >= static_cast<int64_t>(N) * static_cast<int64_t>(H) && static_cast<int64_t>(H) >= static_cast<int64_t>(H) * static_cast<int64_t>(static_cast<int32_t>(1));
}

extern "C" void launch_hc_generic_strided2_bf16(int32_t M, int32_t H, int32_t N, int32_t stride_m, void* x, void* out, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return;
    if (!check_hc_generic_strided2_bf16_scalars(M, H, N, stride_m)) return;
    hc_generic_strided2_bf16<<<block_dim, nullptr, stream>>>(M, H, N, stride_m, static_cast<uint8_t*>(x), static_cast<uint8_t*>(out));
}

extern "C" bool check_launch_hc_generic_strided2_bf16(int32_t M, int32_t H, int32_t N, int32_t stride_m, void* x, uint64_t x_bytes, void* out, uint64_t out_bytes, uint32_t block_dim, void* stream) {
    if (block_dim != 48) return false;
    if (!check_hc_generic_strided2_bf16_scalars(M, H, N, stride_m)) return false;
    uint64_t _req_x = ((static_cast<uint64_t>(M) == 0 || static_cast<uint64_t>(((static_cast<int32_t>(2) * H) - static_cast<int32_t>(1))) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(M) - 1ULL) * static_cast<uint64_t>(stride_m) + (static_cast<uint64_t>(((static_cast<int32_t>(2) * H) - static_cast<int32_t>(1))) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_x = reinterpret_cast<uintptr_t>(x);
    if (!_ptr_x || _ptr_x % 32 || x_bytes < _req_x || _req_x > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_x < x_bytes) return false;
    uint64_t _req_out = ((static_cast<uint64_t>(M) == 0 || static_cast<uint64_t>(N) == 0 || static_cast<uint64_t>(H) == 0) ? 0ULL : ((1ULL + (static_cast<uint64_t>(M) - 1ULL) * static_cast<uint64_t>((N * H)) + (static_cast<uint64_t>(N) - 1ULL) * static_cast<uint64_t>(H) + (static_cast<uint64_t>(H) - 1ULL) * static_cast<uint64_t>(static_cast<int32_t>(1))) * 16ULL + 7ULL) / 8ULL);
    uintptr_t _ptr_out = reinterpret_cast<uintptr_t>(out);
    if (!_ptr_out || _ptr_out % 32 || out_bytes < _req_out || _req_out > (UINTPTR_MAX >> 1) || UINTPTR_MAX - _ptr_out < out_bytes) return false;
    if (_ptr_x <= _ptr_out ? _ptr_out - _ptr_x < _req_x : _ptr_x - _ptr_out < _req_out) return false;
    return true;
}
extern "C" bool launch_checked_hc_generic_strided2_bf16(int32_t M, int32_t H, int32_t N, int32_t stride_m, void* x, uint64_t x_bytes, void* out, uint64_t out_bytes, uint32_t block_dim, void* stream) {
    if (!check_launch_hc_generic_strided2_bf16(M, H, N, stride_m, x, x_bytes, out, out_bytes, block_dim, stream)) return false;
    hc_generic_strided2_bf16<<<block_dim, nullptr, stream>>>(M, H, N, stride_m, static_cast<uint8_t*>(x), static_cast<uint8_t*>(out));
    return true;
}
