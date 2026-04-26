#include "io_szktas_archtest.h"
#include <immintrin.h>
#include <cpuid.h>
#include <stdint.h>

__attribute__((target("xsave")))
JNIEXPORT jint JNICALL Java_io_szktas_archtest_getAvailableVector (JNIEnv *, jobject) {
    unsigned int eax, ebx, ecx, edx;
    jint level = 0;

    if (__get_cpuid(1, &eax, &ebx, &ecx, &edx)) {
        if (edx & (1 << 25)) level = 1;
        if (edx & (1 << 26)) level = 2;
        if (ecx & (1 << 0))  level = 3;
        if (ecx & (1 << 19)) level = 4;
        if (ecx & (1 << 20)) level = 5;
        if ((ecx & (1 << 28)) && (ecx & (1 << 27))) {
            uint64_t xcr0 = _xgetbv(0);
            if ((xcr0 & 6) == 6) {
                level = 6;
                if (__get_cpuid_count(7, 0, &eax, &ebx, &ecx, &edx)) {
                    if (ebx & (1 << 5))  level = 7;
                    if ((ebx & (1 << 16)) && ((xcr0 & 0xe6) == 0xe6)) level = 8;
                }
            }
        }
    }

    return level;
}