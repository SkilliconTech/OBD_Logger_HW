"""Build synthetic DiagRA D-style petrol traces. Run with Python 3.9+."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parent
COMMON = bytes.fromhex('02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F 10 11 12 13 14 15 18 19 1F 21 2C 2D 2E 2F 30 31 32 33 3C 3D 3E 3F 42 43 44 45 46 47 48 49 4A 4B 4C 4D 4E')
JOBS = [(1, p) for p in sorted([1, 0x1C, *COMMON])] + [(2, p) for p in COMMON]
DISCOVERY = [(1, 0), (1, 32), (1, 64), (2, 0), (2, 2), (2, 32), (2, 64), (6, 0), (9, 0)]
HEADER = r"""DiagRA D   Version 26.7.2+65868
Synthetic SkiDrive petrol bench fixture
00011


Windows 11

Date:             12/15/2026, 12:00:00 pm
Protocol-ID:      4
Protocol-Name:    ISO 15765-4 (CAN)
                  Send CAN frames activated
Interface:        Lite XS

XtdMask = 1FFFFFFF
XtdCode = 00000000
StdMask = 7F8
StdCode = 7E8

InterfaceType:    2
Address:          0
PortNumber:       0
BoardCode:        29;31
ShortBoardName:   ATXS
LongBoardName:    Lite XS;Lite XS IP
"""
# Raw petrol sample data. Mode 02 always uses the same stored snapshot.
VALUES = dict(zip(COMMON, (
    '0301 0200 40 78 80 7F 81 80 64 24 0FA0 00 94 41 012C 25 01 33 '
    '9080 8580 9080 8580 012C 0002 00 80 10 A0 00 0010 0000 64 '
    '1770 1770 1700 1700 36B0 0032 8000 15 41 25 25 20 20 20 22 0005 0010'
).split()))
VALUES.update({1:'01870700', 0x1C:'06'})
CYCLE = [(800, 0, 80, 30), (1600, 25, 83, 65), (2400, 50, 86, 105), (1200, 20, 88, 45)]


def request(m, p):
    return bytes([m, p] + ([0] if m == 2 else []))


def hexstr(data):
    return data.hex(' ').upper()


def sample(m, p, step):
    rpm, speed, temp, load = CYCLE[step if m == 1 else 1]
    variable = {4:bytes([load]), 5:bytes([temp+40]), 12:(rpm*4).to_bytes(2,'big'),
                13:bytes([speed]), 16:(rpm//2).to_bytes(2,'big'), 17:bytes([load//2+16])}
    return variable.get(p, bytes.fromhex(VALUES[p]))


def generate(count):
    # All ECUs share RPM, speed, readiness and the simulated stored DTC.
    # Other identifiers are distributed to test per-ECU support masks.
    owners = {j: list(range(count)) if j[1] in (1,2,12,13) else [i % count]
              for i,j in enumerate(JOBS)}
    lines = [HEADER, '    100  Connecting...']
    t = 100
    for step, jobs in enumerate([DISCOVERY]+[JOBS]*len(CYCLE)):
        for m,p in jobs:
            q = request(m,p)
            lines.append(f'TX-CAN:  Std: 7DF   Time: {t:6}   Len:  8   {hexstr((bytes([len(q)])+q).ljust(8,bytes(1)))}')
            for e in owners.get((m,p),range(count)):
                if p % 32 == 0:
                    advertised = [pid for (mode,pid),ids in owners.items() if mode==m and e in ids]
                    mask = sum(1 << (p+32-pid) for pid in advertised if p < pid < p+32)
                    if any(pid>p+32 for pid in advertised):
                        mask |= 1
                    data = mask.to_bytes(4,'big')
                else:
                    data = sample(m,p,step-1)
                r = bytes([m+64])+q[1:]+data
                raw = (bytes([len(r)])+r).ljust(8,bytes(1))
                assert len(raw)==8
                ecu = f'{0x7E8+e:X}'
                at = t+5+3*e
                lines.append(f'RX-CAN:  Std: {ecu}   Time: {at:6}   Len:  8   {hexstr(raw)}')
                if (m,p)==(1,0):
                    lines.append(f'{at:7}  ECU {e} detected, Identifier {ecu}')
                frame = ', Frame 0' if m==2 else ''
                lines.extend([f'{at:7}  Mode {m}, PID {p:02X}{frame}',
                              f'{t:7}  TX:  7DF   Len: {len(q):3}   {hexstr(q)}',
                              f'{at:7}  RX:  {ecu}   Len: {len(r):3}   {hexstr(r)}',''])
            t += 100
    lines.append(f'{t:7}  Connection closed')
    path = ROOT / f'SIM_02_Petrol_{count}ECU_100.log'
    path.write_bytes(('\n'.join(lines)+'\n').replace('\n','\r\n').encode('ascii'))


if __name__=='__main__':
    assert len(set(JOBS))==len(JOBS)==100 and len(VALUES)==51
    config = dict(version=2, operating_mode='obd', bitrate=500000, address_bits=11,
                  tx_id='7DF', rx_id='0', startup_delay_ms=500, run_duration_ms=0,
                  response_timeout_ms=70, round_delay_sec=0,
                  requests=[dict(request=hexstr(request(*j))) for j in JOBS])
    (ROOT/'config_obd.json').write_text(json.dumps(config,indent=2)+'\n',encoding='ascii')
    for count in (4,8):
        generate(count)
