from pathlib import Path
import subprocess
import tempfile

raiz = Path(__file__).resolve().parent.parent
compilador = raiz / "lenguajito"
carpeta = raiz / "pruebas_hito4"

total = 0
correctas = 0

for programa in sorted(carpeta.glob("*.lj")):
    total += 1
    esperado = programa.with_suffix(".out").read_text()

    try:
        nativo = subprocess.run(
            [str(compilador), str(programa), "--run"],
            capture_output=True,
            text=True,
            timeout=15,
            check=True
        )

        assert nativo.stdout == esperado, "Salida --run incorrecta"

        with tempfile.TemporaryDirectory() as tmp:
            asm = Path(tmp) / "programa.s"
            obj = Path(tmp) / "programa.o"
            elf = Path(tmp) / "programa"

            resultado = subprocess.run(
                [str(compilador), str(programa), "--asm"],
                capture_output=True,
                text=True,
                timeout=15,
                check=True
            )

            assert ".globl main" in resultado.stdout
            assert ".text" in resultado.stdout

            asm.write_text(resultado.stdout)

            subprocess.run(
                ["as", "--64", str(asm), "-o", str(obj)],
                check=True,
                timeout=15
            )

            subprocess.run(
                ["gcc", str(obj), "-o", str(elf)],
                check=True,
                timeout=15
            )

            assert elf.read_bytes()[:4] == b"\x7fELF"

            ejecucion = subprocess.run(
                [str(elf)],
                capture_output=True,
                text=True,
                timeout=15,
                check=True
            )

            assert ejecucion.stdout == esperado

        correctas += 1
        print("OK:", programa.name)

    except Exception as error:
        print("ERROR:", programa.name, error)

print(f"\nHito 4 propias: {correctas}/{total}")

raise SystemExit(0 if correctas == total else 1)
