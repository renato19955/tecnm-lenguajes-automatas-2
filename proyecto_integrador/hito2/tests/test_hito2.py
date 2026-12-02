import subprocess, tempfile, pathlib, os
root=pathlib.Path(__file__).resolve().parent.parent
binary=root/('mini.exe' if os.name=='nt' else 'mini')
CASES=[
('impresion','print(7);','7\n',0,''),
('aritmetica','print(2+3*4);','14\n',0,''),
('variables','let x=9; print(x);','9\n',0,''),
('asignacion','let x=1; x=5; print(x);','5\n',0,''),
('bloques','let x=2; {let y=3;print(y);}print(x);','3\n2\n',0,''),
('sombreado','let x=1; {let x=2;print(x);}print(x);','2\n1\n',0,''),
('if verdadero','if(1){print(10);}else{print(20);}','10\n',0,''),
('if falso','if(0){print(10);}else{print(20);}','20\n',0,''),
('while','let x=0;while(x<3){print(x);x=x+1;}','0\n1\n2\n',0,''),
('comparaciones','print(3>=2);print(2==3);','1\n0\n',0,''),
('E01 no declarada','print(z);','',1,'E01'),
('E01 sin valor','let z;print(z);','',1,'E01'),
('E02 redeclaracion','let x=1;let x=2;','',1,'E02'),
('S01 sintaxis','print(1)','',1,'S01'),
]
passed=0
for name,src,out,rc,err in CASES:
    with tempfile.NamedTemporaryFile(mode='w',suffix='.mini',delete=False,encoding='utf-8') as f:
        f.write(src); path=f.name
    try:
        p=subprocess.run([str(binary),'--run',path],capture_output=True,text=True,timeout=5)
        ok=(p.returncode==rc and (p.stdout==out if rc==0 else True) and (err in p.stderr))
        print(('PASS' if ok else 'FAIL')+' '+name)
        if not ok:print('  return=',p.returncode,'stdout=',repr(p.stdout),'stderr=',repr(p.stderr))
        passed+=ok
    finally:os.unlink(path)
print(f'RESULTADO: {passed}/{len(CASES)}')
raise SystemExit(0 if passed==len(CASES) else 1)
