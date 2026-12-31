/* Unrelated run_code branches must fail if the replay-only harness reaches them. */
#include <stdlib.h>
void replay_nav_unexpected(void) { abort(); }
#define UNUSED(name) extern void name(void) __attribute__((alias("replay_nav_unexpected")))
UNUSED(set_branch); UNUSED(studio_edited); UNUSED(leave_session); UNUSED(goto_mode);
UNUSED(apps_season_current); UNUSED(nav_toggle_credits); UNUSED(apps_ai_filter);
UNUSED(plat_net_available); UNUSED(apps_button); UNUSED(net_profile_dir);
UNUSED(net_options_load); UNUSED(textinput_set); UNUSED(net_server_text);
UNUSED(apps_set_message); UNUSED(net_downloads_served); UNUSED(net_bookmarks_load);
UNUSED(net_option); UNUSED(port_on); UNUSED(net_list_refresh); UNUSED(log_line);
