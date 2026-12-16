// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Twin of func_8003023C that passes the table D_8006E594 and the angle in
// `arg` instead of the descriptor in `arg`.
void func_800301FC(Particle* node) {
    if (node->color.c.life == 1) {
        func_800306DC(&D_8006E594, NULL, &node->x, node->arg.val);
    }
}
