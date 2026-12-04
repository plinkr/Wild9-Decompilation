// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "functions.h"
#include "globals.h"
DRAWENV* PutDrawEnv(DRAWENV* env) {
    if (D_80075478.level >= 2) {
        D_80075474(D_80069698, env);
    }
    func_8005B130(&env->dr_env, env);
    ((P_TAG*)&env->dr_env)->addr = 0xFFFFFF;
    D_80075470->addque2(
        (GpuExec)D_80075470->cwc, &env->dr_env, sizeof(DR_ENV), 0);
    memcpy(&D_80075478.draw, env, sizeof(DRAWENV));
    return env;
}
