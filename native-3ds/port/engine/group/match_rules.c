/* Group play during the match: the rules (group_rules.h). The scene's side is tools/group_edits/group_match.py and
 * port/engine/group/group.c (mp_group_pause_legend, mp_group_pause_shot). */
#include <group_rules.h>

int gr_pause_legend_shown(int group, int me, int pauser)
{
    return !group || pauser == me;
}

int gr_pause_shot_allowed(int online, int group, int me, int pauser)
{
    return (!online || group) && gr_pause_legend_shown(group, me, pauser);
}
