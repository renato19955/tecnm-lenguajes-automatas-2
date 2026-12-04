from pathlib import Path
import subprocess
root = Path(__file__).resolve().parents[2]
expected = {'hito3_plegado.lj': 'print 10\n', 'hito3_control.lj': 'x = 2\n_t0 = x < 3\nifFalso _t0 goto L1\n_t1 = x + 1\nprint _t1\ngoto L2\nL1:\nprint 0\nL2:\nL3:\n_t2 = x < 5\nifFalso _t2 goto L4\n_t3 = x + 1\nx = _t3\ngoto L3\nL4:\nprint x\n', 'hito3_unario.lj': 'x = 3\n_t0 = -x\nprint _t0\nprint 20\n'}
for name, out in expected.items():
    r = subprocess.run([str(root/'lenguajito'), str(Path(__file__).parent/name), '--tac'], capture_output=True, text=True)
    assert r.returncode == 0 and r.stdout == out, (name, r.stdout, r.stderr)
    print('OK', name)
print('3/3 pruebas propias superadas')
