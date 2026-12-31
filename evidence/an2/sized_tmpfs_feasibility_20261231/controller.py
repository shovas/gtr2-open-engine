#!/usr/bin/env python3
"""Guard one synthetic namespace attempt; retain marker on ambiguous cleanup."""
import os, pathlib, re, selectors, signal, subprocess, sys, time
work = pathlib.Path(__file__).resolve().parent
marker = work / 'RECOVERY_REQUIRED'
marker.write_text('Namespace attempt in progress; confirm process and mount teardown.\n')
child = None
deadline = time.monotonic() + 27
def deadline_handler(_signum, _frame):
    if child is not None and child.poll() is None:
        try: os.killpg(child.pid, signal.SIGKILL)
        except ProcessLookupError: pass
    os.write(2, b'CONTROLLER_DEADLINE=expired; marker retained\n')
    os._exit(81)
signal.signal(signal.SIGALRM, deadline_handler)
signal.setitimer(signal.ITIMER_REAL, 27)
parent_ns = os.readlink('/proc/self/ns/mnt')
cmd = ['unshare', '--user', '--map-root-user', '--mount', '--propagation', 'private', 'bash', str(work/'fixture.sh'), str(work), parent_ns]
signal.pthread_sigmask(signal.SIG_BLOCK, {signal.SIGALRM})
try:
    p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, start_new_session=True)
    child = p
finally:
    signal.pthread_sigmask(signal.SIG_UNBLOCK, {signal.SIGALRM})
sel=selectors.DefaultSelector();sel.register(p.stdout, selectors.EVENT_READ)
start=time.monotonic(); term_at=None; killed=False; overflow=False; chunks=[]; total=0
while True:
    now=time.monotonic()
    if term_at is None and now-start >= 20:
        try: os.killpg(p.pid, signal.SIGTERM)
        except ProcessLookupError: pass
        term_at=now
    if term_at is not None and not killed and now-term_at >= 2:
        try: os.killpg(p.pid, signal.SIGKILL)
        except ProcessLookupError: pass
        killed=True
    for key,_ in sel.select(0.1):
        data=os.read(key.fd,4096)
        if not data: sel.unregister(key.fileobj)
        else:
            total+=len(data)
            if total<=131072: chunks.append(data)
            elif not overflow:
                overflow=True
                try: os.killpg(p.pid, signal.SIGKILL)
                except ProcessLookupError: pass
    if p.poll() is not None and not sel.get_map(): break
    if now-start >= 25: break
try: rc=p.wait(timeout=1)
except subprocess.TimeoutExpired: rc=None
out=b''.join(chunks).decode('utf-8','replace'); print(out,end='')
match=re.search(r'^NAMESPACE=(mnt:\[\d+\])$',out,re.M)
ns=match.group(1) if match else None
remaining=[]; unknown=[]; census_overflow=False
for entry in pathlib.Path('/proc').iterdir():
    if time.monotonic() >= deadline:
        census_overflow=True
        break
    if not entry.name.isdigit(): continue
    try:
        if entry.stat().st_uid != os.getuid(): continue
        st=(entry/'stat').read_text().rsplit(')',1)[1].split()
        group=int(st[2]); namespace=os.readlink(entry/'ns/mnt')
        if group==p.pid or (ns and namespace==ns):
            if len(remaining)<64: remaining.append(entry.name)
            else: census_overflow=True
    except FileNotFoundError: continue
    except (OSError,ValueError,IndexError):
        if len(unknown)<64: unknown.append(entry.name)
        else: census_overflow=True
mountpoint=work/'mount'
host_mounted=False; mountinfo_unknown=False; mountinfo_bytes=0
try:
    with open('/proc/self/mountinfo', encoding='utf-8') as mountinfo:
        for line in mountinfo:
            mountinfo_bytes+=len(line)
            if mountinfo_bytes>2097152 or time.monotonic() >= deadline:
                mountinfo_unknown=True
                break
            fields=line.split()
            if len(fields)<5:
                mountinfo_unknown=True
                break
            if fields[4]==str(mountpoint): host_mounted=True
except OSError:
    mountinfo_unknown=True
clean=(rc is not None and not remaining and not unknown and not census_overflow and not host_mounted and not mountinfo_unknown and not overflow and term_at is None)
if 'MOUNT_CREATED=1' in out and 'CLEANUP_UNMOUNT=ok' not in out: clean=False
if ns and (ns==parent_ns or 'CLEANUP_UNMOUNT=failed' in out): clean=False
if not ns and not (rc and 'unshare failed' in out): clean=False
print('CONTROLLER_RC=%s TIMEOUT=%s OUTPUT_OVERFLOW=%s'%(rc,term_at is not None,overflow))
print('CONTROLLER_NAMESPACE=%s PARENT_NAMESPACE=%s REMAINING=%s UNKNOWN=%s CENSUS_OVERFLOW=%s HOST_MOUNTED=%s MOUNTINFO_UNKNOWN=%s'%(ns,parent_ns,remaining,unknown,census_overflow,host_mounted,mountinfo_unknown))
if clean:
    print('CONTROLLER_CLEANUP=verified', flush=True)
    signal.setitimer(signal.ITIMER_REAL, 0)
    marker.unlink()
else:
    print('CONTROLLER_CLEANUP=ambiguous marker retained')
    sys.exit(80)
