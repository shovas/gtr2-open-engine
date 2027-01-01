#!/usr/bin/env python3
"""Card99cr: single-use synthetic negative control; never a Wine supervisor.

Run only after independent review. The caller supplies an already validated,
private scratch root. This program never unlinks the recovery marker or stage.
"""
import argparse
import json
import os
import secrets
import select
import signal
import stat
import sys
import tempfile
import time

MAX_LOG = 64 * 1024
MAX_PIPE = 4096
HANDSHAKE_S = 4.0
DEADLINE_S = 28.0
GUARDIAN_EXPIRY_S = 22
DUMMY_EXPIRY_S = 16


def proc_identity(pid):
    with open('/proc/%d/stat' % pid, encoding='ascii') as stream:
        data = stream.read(8192)
    fields = data[data.rfind(')') + 2:].split()
    with open('/proc/%d/status' % pid, encoding='ascii') as stream:
        uidline = next(line for line in stream if line.startswith('Uid:'))
    return {'pid': pid, 'ppid': int(fields[1]), 'sid': int(fields[3]),
            'start': int(fields[19]), 'uid': int(uidline.split()[1])}


def pidfd_exited(fd):
    return bool(select.select([fd], [], [], 0)[0])


def pin_live(pid, expected):
    """Bind pidfd to the same live UID/start-time tuple on both sides."""
    before = proc_identity(pid)
    if before != expected or before['uid'] != os.getuid():
        raise RuntimeError('identity mismatch before pidfd acquisition')
    fd = os.pidfd_open(pid, 0)
    try:
        if pidfd_exited(fd) or proc_identity(pid) != before or pidfd_exited(fd):
            raise RuntimeError('identity changed or exited during acquisition')
    except BaseException:
        os.close(fd)
        raise
    return fd


def write_all(fd, payload):
    while payload:
        n = os.write(fd, payload)
        if n <= 0:
            raise OSError('short write')
        payload = payload[n:]


def child_send(fd, value):
    # Each one-line handshake is smaller than POSIX PIPE_BUF.
    line = (json.dumps(value, sort_keys=True) + '\n').encode('ascii')
    if len(line) > 1024:
        os._exit(111)
    os.write(fd, line)


def spawn_guardian(write_fd, read_fd, token):
    """The only process creation in this fixture: guardian, then its dummy."""
    pid = os.fork()
    if pid:
        return pid
    # First child actions arm independent expiration even on handshake failure.
    signal.signal(signal.SIGALRM, signal.SIG_DFL)
    signal.pthread_sigmask(signal.SIG_UNBLOCK, {signal.SIGALRM, signal.SIGTERM})
    signal.alarm(GUARDIAN_EXPIRY_S)
    signal.signal(signal.SIGTERM, signal.SIG_DFL)
    os.close(read_fd)
    try:
        guardian = proc_identity(os.getpid())
        dummy_pid = os.fork()
        if not dummy_pid:
            signal.signal(signal.SIGALRM, signal.SIG_DFL)
            signal.pthread_sigmask(signal.SIG_UNBLOCK, {signal.SIGALRM, signal.SIGTERM})
            signal.alarm(DUMMY_EXPIRY_S)
            signal.signal(signal.SIGTERM, signal.SIG_DFL)
            os.setsid()
            child_send(write_fd, {'kind': 'dummy', 'token': token,
                                  'identity': proc_identity(os.getpid())})
            os.close(write_fd)
            while True:
                signal.pause()
        child_send(write_fd, {'kind': 'guardian', 'token': token,
                              'identity': guardian, 'dummy_pid': dummy_pid})
        os.close(write_fd)
        while True:
            signal.pause()
    except BaseException:
        os._exit(112)


def allowed_ack(ack, token, stage_id):
    """This is a synthetic reject-only policy, not authenticated Wine cleanup."""
    return isinstance(ack, dict) and ack == {'token': token, 'stage': stage_id,
                                              'cleanup': 'verified'}


def fsync_dir(path):
    fd = os.open(path, os.O_RDONLY | os.O_DIRECTORY | os.O_NOFOLLOW)
    try:
        os.fsync(fd)
    finally:
        os.close(fd)


def file_id(path):
    st = os.stat(path, follow_symlinks=False)
    return [st.st_dev, st.st_ino, st.st_uid, st.st_mode]


def run(root):
    if not hasattr(os, 'pidfd_open') or not hasattr(signal, 'pidfd_send_signal'):
        raise RuntimeError('pidfd_open / pidfd_send_signal unavailable before launch')
    root = os.path.abspath(root)
    st = os.lstat(root)
    if not stat.S_ISDIR(st.st_mode) or st.st_uid != os.getuid() or st.st_mode & 0o077:
        raise RuntimeError('scratch root must be an owner-only directory')
    start = time.monotonic()
    stage = tempfile.mkdtemp(prefix='guardian-control.', dir=root)
    os.chmod(stage, 0o700)
    fsync_dir(root)
    stage_id = file_id(stage)
    token = secrets.token_hex(32)
    marker = os.path.join(stage, 'RECOVERY_REQUIRED.json')
    marker_fd = os.open(marker, os.O_WRONLY | os.O_CREAT | os.O_EXCL | os.O_NOFOLLOW, 0o600)
    try:
        write_all(marker_fd, (json.dumps({'token': token, 'stage': stage_id,
                                          'state': 'RECOVERY_REQUIRED'}, sort_keys=True) + '\n').encode())
        os.fsync(marker_fd)
    finally:
        os.close(marker_fd)
    fsync_dir(stage)
    marker_id = file_id(marker)
    log_fd = os.open(os.path.join(stage, 'events.jsonl'),
                     os.O_WRONLY | os.O_CREAT | os.O_EXCL | os.O_NOFOLLOW, 0o600)
    fsync_dir(stage)
    used = 0

    def event(kind, **details):
        nonlocal used
        row = {'event': kind, 'elapsed_ms': int((time.monotonic()-start)*1000), **details}
        data = (json.dumps(row, sort_keys=True) + '\n').encode('ascii')
        if used + len(data) > MAX_LOG:
            raise RuntimeError('event log cap exceeded')
        write_all(log_fd, data)
        used += len(data)
        os.fsync(log_fd)

    def check_marker():
        if file_id(stage) != stage_id or file_id(marker) != marker_id:
            raise RuntimeError('stage/marker identity changed')
        fd = os.open(marker, os.O_RDONLY | os.O_NOFOLLOW)
        try:
            st = os.fstat(fd)
            if [st.st_dev, st.st_ino, st.st_uid, st.st_mode] != marker_id:
                raise RuntimeError('opened marker identity changed')
            raw = os.read(fd, 4097)
            if len(raw) > 4096:
                raise RuntimeError('marker too large')
            saved = json.loads(raw)
        finally:
            os.close(fd)
        if saved != {'token': token, 'stage': stage_id, 'state': 'RECOVERY_REQUIRED'}:
            raise RuntimeError('marker content changed')

    print('RECOVERY_STAGE', stage, flush=True)
    guardian_fd = dummy_fd = None
    guardian_pid = None
    try:
        check_marker()
        event('marker_pinned', stage=stage_id, marker=marker_id)
        rfd, wfd = os.pipe()
        try:
            guardian_pid = spawn_guardian(wfd, rfd, token)
            os.close(wfd)
            wfd = -1
            deadline = min(start + DEADLINE_S, time.monotonic() + HANDSHAKE_S)
            data = b''
            while data.count(b'\n') < 2:
                remaining = deadline - time.monotonic()
                if remaining <= 0 or not select.select([rfd], [], [], remaining)[0]:
                    raise RuntimeError('handshake timeout')
                chunk = os.read(rfd, MAX_PIPE + 1 - len(data))
                if not chunk or len(data) + len(chunk) > MAX_PIPE:
                    raise RuntimeError('handshake EOF/overflow')
                data += chunk
            rows = [json.loads(line) for line in data.splitlines()]
            if len(rows) != 2 or {r.get('kind') for r in rows} != {'guardian', 'dummy'}:
                raise RuntimeError('unexpected handshake')
            messages = {row['kind']: row for row in rows}
            g = messages['guardian']; d = messages['dummy']
            if g['token'] != token or d['token'] != token:
                raise RuntimeError('handshake token mismatch')
            gi = g['identity']; di = d['identity']
            if gi['pid'] != guardian_pid or gi['ppid'] != os.getpid():
                raise RuntimeError('guardian parent mismatch')
            if di['pid'] != g['dummy_pid'] or di['ppid'] != guardian_pid or di['sid'] != di['pid']:
                raise RuntimeError('dummy parent/session mismatch')
            guardian_fd = pin_live(guardian_pid, gi)
            dummy_fd = pin_live(di['pid'], di)
            # Recheck both while still live and before the first signal.
            if proc_identity(guardian_pid) != gi or proc_identity(di['pid']) != di:
                raise RuntimeError('identity changed before signal')
            if pidfd_exited(guardian_fd) or pidfd_exited(dummy_fd):
                raise RuntimeError('child exited before signal')
            with open('/proc/%d/task/%d/children' % (guardian_pid, guardian_pid), encoding='ascii') as stream:
                children = stream.read(4096).split()
            with open('/proc/%d/task/%d/children' % (di['pid'], di['pid']), encoding='ascii') as stream:
                dummy_children = stream.read(4096).split()
            if children != [str(di['pid'])] or dummy_children:
                raise RuntimeError('unexpected child process')
            check_marker()
            event('identity_pinned', guardian=gi, dummy=di, observed_guardian_children=children)
            signal.pidfd_send_signal(guardian_fd, signal.SIGKILL)
            if not select.select([guardian_fd], [], [], max(0, start + DEADLINE_S - time.monotonic()))[0]:
                raise RuntimeError('guardian exit timeout')
            _, status = os.waitpid(guardian_pid, 0)
            guardian_pid = None
            if not os.WIFSIGNALED(status) or os.WTERMSIG(status) != signal.SIGKILL:
                raise RuntimeError('guardian exit not expected SIGKILL')
            event('guardian_exit', signal='SIGKILL')
            # Parent identity necessarily changes after guardian death. pidfd remains pinned.
            if pidfd_exited(dummy_fd):
                raise RuntimeError('dummy already exited: liveness UNKNOWN')
            now = proc_identity(di['pid'])
            if (now['pid'], now['uid'], now['start'], now['sid']) != (di['pid'], di['uid'], di['start'], di['sid']):
                raise RuntimeError('dummy identity changed')
            event('dummy_alive_after_guardian', identity=now)
            cases = {'absent': None,
                     'stale': {'token': 'stale', 'stage': stage_id, 'cleanup': 'verified'},
                     'mismatched': {'token': token, 'stage': [0, 0, 0, 0], 'cleanup': 'verified'}}
            for name, ack in cases.items():
                if allowed_ack(ack, token, stage_id):
                    raise RuntimeError('invalid ack accepted: ' + name)
                check_marker()
                event('ack_rejected', case=name)
            check_marker()
            if pidfd_exited(dummy_fd):
                raise RuntimeError('dummy exited before identity-safe stop')
            signal.pidfd_send_signal(dummy_fd, signal.SIGTERM)
            remaining = max(0, start + DEADLINE_S - time.monotonic())
            if not select.select([dummy_fd], [], [], remaining)[0]:
                raise RuntimeError('dummy exit timeout')
            # Detached grandchild need not be waitable by us: pidfd readiness only.
            event('dummy_exit_observed_by_pidfd', reaped_by_outer=False)
            check_marker()
            event('negative_control_complete', marker_retained=True)
            print('RESULT PASS: synthetic known-child control; marker retained', flush=True)
            return 0
        finally:
            os.close(rfd)
            if wfd >= 0:
                os.close(wfd)
    except BaseException as exc:
        try:
            event('STOP', reason=type(exc).__name__ + ': ' + str(exc), marker_retention='not_checked')
        except BaseException:
            pass
        print('RESULT STOP:', type(exc).__name__, str(exc), flush=True)
        print('Recovery: retain stage and marker; no unverified process signals.', flush=True)
        return 1
    finally:
        if guardian_fd is not None:
            os.close(guardian_fd)
        if dummy_fd is not None:
            os.close(dummy_fd)
        os.close(log_fd)
        # No generic process kill, waitpid-on-unknown, marker unlink, or stage deletion.


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--scratch-root', required=True, help='existing owner-only private scratch directory')
    args = parser.parse_args()
    try:
        return run(args.scratch_root)
    except Exception as exc:
        print('PRELAUNCH STOP:', type(exc).__name__, str(exc), file=sys.stderr)
        return 1


if __name__ == '__main__':
    sys.exit(main())
