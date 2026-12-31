#!/usr/bin/env python3
"""Run controller transition and PC slot state bodies with fake hardware and I/O."""
import pathlib
import subprocess
import tempfile
repo = pathlib.Path(__file__).resolve().parent.parent
controls = (repo / 'game/controls.c').read_text()
pc = (repo / 'platforms/pc/src/platform/plat_pc_dinput.c').read_text()

def extract(source, anchor):
    start = source.index(anchor)
    brace = source.index('{', start)
    depth = 0
    for i in range(brace, len(source)):
        if source[i] == '{': depth += 1
        elif source[i] == '}':
            depth -= 1
            if not depth: return source[start:i + 1]
    raise ValueError(anchor)

with tempfile.TemporaryDirectory(prefix='controller-integration.') as tmp:
    folder = pathlib.Path(tmp)
    state = pc[pc.index('typedef struct JoyMem {'):pc.index('static int keep_on(void)')]
    names = ('static void game_path(', 'static void slots_save(', 'static void slots_path(',
             'static void game_missing_file(', 'static void game_load(const char *player) {',
             'static int ctrl_keys_hook(', 'void controls_vita_file(', 'void controls_load(',
             'void controls_save(', 'void controls_set_player(', 'void controls_test_game(')
    (folder/'pc_slot_state.inc').write_text(state)
    (folder/'pc_slot_bodies.inc').write_text('\n'.join(extract(pc,n) for n in ('int plat_joy_memory(', 'void plat_joy_memory_save(')))
    (folder/'control_bodies.inc').write_text('\n'.join(extract(controls,n) for n in names))
    exe=folder/'test'
    subprocess.run(['cc','-std=c99','-O0','-I'+str(folder),str(repo/'tests/test_controller_path_integration_seams.c'),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
