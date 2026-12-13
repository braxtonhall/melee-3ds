/* Host tests for group play's match rules (port/engine/group/match_rules.c): the pause legends follow the pause's owner.
 * Run by tools/test_group.py. */
#include <group_rules.h>
#include <stdio.h>

static int failures;
#define CHECK(c) do { if (!(c)) { printf("group_match: FAIL line %d: %s\n", __LINE__, #c); ++failures; } } while (0)

int main(void)
{
    int me, pauser;
    /* outside a group every pause shows its legends, whoever paused */
    for (pauser = 0; pauser < 4; pauser++) {
        CHECK(gr_pause_legend_shown(0, 0, pauser));
    }
    /* in a group only the console whose port paused sees them */
    for (me = 0; me < 4; me++) {
        for (pauser = 0; pauser < 4; pauser++) {
            CHECK(gr_pause_legend_shown(1, me, pauser) == (me == pauser));
        }
    }
    /* P1 paused, then dropped: its pause is released for it; P2 pausing next owns the new pause */
    CHECK(!gr_pause_legend_shown(1, 1, 0));
    CHECK(gr_pause_legend_shown(1, 1, 1));
    CHECK(!gr_pause_legend_shown(1, 2, 1));
    /* pause pictures: on one console, the pauser is always the player here */
    for (pauser = 0; pauser < 4; pauser++) {
        CHECK(gr_pause_shot_allowed(0, 0, 0, pauser));
    }
    /* Slippi online play (not a group) has no pause pictures */
    CHECK(!gr_pause_shot_allowed(1, 0, 0, 0));
    CHECK(!gr_pause_shot_allowed(1, 0, 1, 1));
    /* in a group match (on the online match) only the pausing port's console takes them */
    for (me = 0; me < 4; me++) {
        for (pauser = 0; pauser < 4; pauser++) {
            CHECK(gr_pause_shot_allowed(1, 1, me, pauser) == (me == pauser));
        }
    }
    /* they follow the legend: a console that shows the Z legend is the one that can shoot */
    for (me = 0; me < 4; me++) {
        for (pauser = 0; pauser < 4; pauser++) {
            CHECK(gr_pause_shot_allowed(1, 1, me, pauser) == gr_pause_legend_shown(1, me, pauser));
        }
    }
    if (failures == 0) {
        printf("group_match: ok\n");
    }
    return failures != 0;
}
