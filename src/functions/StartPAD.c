// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

s32 StartPAD(void) {
    StartPAD2();
    ChangeClearPAD(0);
    EnablePAD();
    return 1;
}
