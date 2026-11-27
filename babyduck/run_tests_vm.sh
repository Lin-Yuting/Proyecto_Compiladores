#!/usr/bin/env bash
# run_tests_vm.sh — Corre los casos de ejecución de la máquina virtual.
#
# Uso:  ./run_tests_vm.sh            (o:  make test-vm)
#
# Para cada tests_vm/vm_XX.bd:
#   1. ./babyduck --obj tests_vm/vm_XX.obj tests_vm/vm_XX.bd   (compila al OBJ)
#   2. ./babyduck_vm tests_vm/vm_XX.obj < vm_XX.in              (ejecuta; .in es opcional)
#   3. compara la salida (stdout + errores) con tests_vm/vm_XX.esperado
#
# Además escribe tests_vm/resultados.md con el código, la entrada,
# lo esperado y lo obtenido de cada caso.

DIR="tests_vm"
CASOS="$DIR/casos.txt"
REPORTE="$DIR/resultados.md"
COMP="./babyduck"
VM="./babyduck_vm"

for b in "$COMP" "$VM"; do
  if [ ! -x "$b" ]; then echo "No existe $b. Corre 'make babyduck babyduck_vm' primero."; exit 1; fi
done

descripcion() { grep "^$1 |" "$CASOS" 2>/dev/null | sed 's/^[^|]*| *//'; }

pasan=0; fallan=0; total=0
{ echo "# Resultados de ejecución (máquina virtual)"; echo; } > "$REPORTE"

printf "%-7s %-9s %s\n" "CASO" "RESULTADO" "QUÉ PRUEBA"
for fuente in "$DIR"/vm_*.bd; do
  caso=$(basename "$fuente" .bd)
  obj="$DIR/$caso.obj"; entrada="$DIR/$caso.in"; esperado="$DIR/$caso.esperado"
  total=$((total+1))

  if ! "$COMP" --obj "$obj" "$fuente" > /dev/null 2>&1; then
    obtenido="(no compiló)"
  elif [ -f "$entrada" ]; then
    obtenido=$("$VM" "$obj" < "$entrada" 2>&1)
  else
    obtenido=$("$VM" "$obj" < /dev/null 2>&1)
  fi

  if [ -f "$esperado" ] && [ "$obtenido" == "$(cat "$esperado")" ]; then
    r="PASA"; pasan=$((pasan+1))
  else
    r="FALLA"; fallan=$((fallan+1))
  fi
  printf "%-7s %-9s %s\n" "$caso" "$r" "$(descripcion "$caso")"

  {
    echo "## $caso — $r"; echo; echo "$(descripcion "$caso")"; echo
    echo '```'; cat "$fuente"; echo '```'; echo
    if [ -f "$entrada" ]; then echo "Entrada:"; echo '```'; cat "$entrada"; echo '```'; echo; fi
    echo "Esperado:"; echo '```'; cat "$esperado" 2>/dev/null; echo '```'; echo
    echo "Obtenido:"; echo '```'; echo "$obtenido"; echo '```'; echo
  } >> "$REPORTE"
done

echo
echo "Resultado: $pasan pasan, $fallan fallan, de $total casos."
echo "Detalle en $REPORTE"
[ "$fallan" -eq 0 ]
