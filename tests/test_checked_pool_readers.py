#!/usr/bin/env python3
"""Compile unmodified pool reader bodies with bounded, explicit synthetic seams."""
import pathlib, subprocess, sys, tempfile
root = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(root / 'tools'))
from veh_guard_census import extract
field = (root / 'game/apps_field.c').read_text()
listing = (root / 'game/apps_lists.c').read_text()
with tempfile.TemporaryDirectory(prefix='checked-pool-readers.') as tmp:
    p = pathlib.Path(tmp)
    for name, text, marker in [
        ('list.inc', listing, 'static void rows_opponent_cars('),
        ('count.inc', field, 'int apps_ai_count('),
        ('add.inc', field, 'static void field_add_one('),
        ('nth.inc', field, 'static const CatalogItem *ai_nth('),
        ('file.inc', field, 'int apps_ai_file('),
    ]:
        (p / name).write_text(extract(text, marker))
    exe = p / 'test'
    subprocess.run(['cc', '-std=c99', '-Wall', '-Wextra', '-Werror', '-I'+str(p), str(root/'tests/test_checked_pool_readers.c'), '-o', str(exe)], check=True, timeout=20)
    subprocess.run([str(exe)], check=True, timeout=10)
