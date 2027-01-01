/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _RESOLVE_BTFIDS_COMPAT_H
#define _RESOLVE_BTFIDS_COMPAT_H

/* GCC/Clang atomics provide helpers missing in this 4.19 tools tree. */
#ifndef smp_load_acquire
#define smp_load_acquire(p) __atomic_load_n((p), __ATOMIC_ACQUIRE)
#endif
#ifndef smp_store_release
#define smp_store_release(p, v) __atomic_store_n((p), (v), __ATOMIC_RELEASE)
#endif

#endif
