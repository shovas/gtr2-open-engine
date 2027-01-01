#!/usr/bin/env python3
"""Synthetic inputs, actual standings and monitor grouping; no asset data."""
import pathlib,subprocess,tempfile
root=pathlib.Path(__file__).resolve().parent.parent
src=(root/'tests/test_qualifying_dq_standings.c').read_text()
src=src[:src.index('int main(void)')]
src=src.replace('int g_active=1', 'static const char *fake_player_class="GT", *fake_bot_class="GT";\nint g_active=1')
needle='str_copy(c,cc,"GT");'
assert src.count(needle)==2
src=src.replace(needle,'str_copy(c,cc,fake_player_class);',1).replace(needle,'str_copy(c,cc,fake_bot_class);',1)
src += r'''
int main(void) {
    RaceStanding rows[2]; char line[512]; int n;
    g_sessions[0].kind=SES_QUALIFY;g_lap=1;g_best_lap=70;fake_ai_best=80;g_clock=1;
    fake_player_class="abcdefghijklmnoONE";fake_bot_class="abcdefghijklmnoTWO";
    g_rank_at=-1; n=race_standings(rows,2);
    if(n!=2 || strcmp(rows[0].cls,rows[1].cls))return 1;
    monitor_row(rows,1,line,sizeof(line));
    if(!strstr(line,"\tAI\tTeam\t2\t"))return 2;
    fake_player_class="GT";fake_bot_class="LMP";g_rank_at=-1;g_clock++;
    n=race_standings(rows,2);monitor_row(rows,1,line,sizeof(line));
    if(n!=2 || !strstr(line,"\tAI\tTeam\t1\t"))return 3;
    fake_bot_class="gt";g_rank_at=-1;g_clock++;
    n=race_standings(rows,2);monitor_row(rows,1,line,sizeof(line));
    if(n!=2 || !strstr(line,"\tAI\tTeam\t2\t"))return 4;
    puts("PASS production standings and monitor group truncated class identity");return 0;
}
'''
app=(root/'game/apps_lists.c').read_text();start=app.index('static void monitor_row(');end=app.index('\n}\n',start)+3
with tempfile.TemporaryDirectory(prefix='class-standing.') as d:
    p=pathlib.Path(d);(p/'fixture.c').write_text(src);(p/'monitor_row.inc').write_text(app[start:end]);exe=p/'test'
    subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(root/'game'),'-I'+str(p),str(p/'fixture.c'),str(root/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True,timeout=15)
    subprocess.run([str(exe)],check=True,timeout=10)
