#!/usr/bin/env bash
# run_tests.sh — Corre el test plan de BabyDuck.
#
# Uso:  ./run_tests.sh            (o:  make test)
#
# Lee tests/esperados.txt, corre ./babyduck con cada programa tests/test_XX.bd
# y compara el resultado obtenido con el esperado:
#   Aceptado  babyduck termina sin errores
#   Lexico    el error lo reporta el lexer   ("error léxico")
#   Sintaxis  el error lo reporta el parser  ("error de sintaxis")
#   Semantica el error es semántico           ("error semántico")
# La comparación ignora mayúsculas y acentos ("LEXICO" o "Léxico" también valen).
#
# Además escribe tests/resultados.md con el código de cada programa,
# lo esperado, lo obtenido y la salida de babyduck.

DIR="tests"
ESPERADOS="$DIR/esperados.txt"
REPORTE="$DIR/resultados.md"
BIN="./babyduck"

ACEPTADO="Aceptado"
ERR_LEXICO="Lexico"
ERR_SINTAXIS="Sintaxis"
ERR_SEMANTICA="Semantica"

if [ ! -x "$BIN" ]; then echo "No existe $BIN. Corre 'make' primero."; exit 1; fi
if [ ! -f "$ESPERADOS" ]; then echo "No existe $ESPERADOS."; exit 1; fi

trim() { local s="$1"; s="${s#"${s%%[![:space:]]*}"}"; s="${s%"${s##*[![:space:]]}"}"; printf "%s" "$s"; }

# Minúsculas, sin acentos y sin espacios repetidos, para comparar.
normaliza() {
  printf "%s" "$1" | tr 'A-Z' 'a-z' \
    | sed 's/á/a/g; s/é/e/g; s/í/i/g; s/ó/o/g; s/ú/u/g; s/Á/a/g; s/É/e/g; s/Í/i/g; s/Ó/o/g; s/Ú/u/g; s/  */ /g'
}

# Rellena con espacios hasta N caracteres (cuenta acentos como un carácter).
rellena() { local s="$1" n="$2"; printf "%s" "$s"; local i=${#s}; while [ $i -lt $n ]; do printf " "; i=$((i+1)); done; }

pasan=0; fallan=0
resumen=""; detalle=""

rellena "CASO" 9; rellena "ESPERADO" 10; rellena "OBTENIDO" 10; rellena "" 7; echo "QUÉ PRUEBA"

while IFS= read -r linea || [ -n "$linea" ]; do
  # Títulos de grupo, comentarios y líneas vacías
  case "$linea" in
    "## "*)
      titulo="${linea#\#\# }"
      printf "\n%s\n" "$titulo"
      resumen+="| **$titulo** | | | | |"$'\n'
      detalle+=$'\n'"### $titulo"$'\n'
      continue ;;
    "#"*|"") continue ;;
  esac

  IFS='|' read -r nombre esperado desc <<< "$linea"
  nombre="$(trim "$nombre")"; esperado="$(trim "$esperado")"; desc="$(trim "$desc")"
  programa="$DIR/$nombre.bd"

  if [ ! -f "$programa" ]; then
    printf "%-8s falta el archivo %s\n" "$nombre" "$programa"
    fallan=$((fallan+1)); continue
  fi

  salida="$("$BIN" "$programa" 2>&1)"
  codigo=$?
  if [ $codigo -eq 0 ]; then obtenido="$ACEPTADO"
  elif printf "%s" "$salida" | grep -q "error léxico"; then obtenido="$ERR_LEXICO"
  elif printf "%s" "$salida" | grep -q "error semántico"; then obtenido="$ERR_SEMANTICA"
  else obtenido="$ERR_SINTAXIS"
  fi

  if [ "$(normaliza "$obtenido")" = "$(normaliza "$esperado")" ]; then estado="PASA"; pasan=$((pasan+1))
  else estado="FALLA"; fallan=$((fallan+1))
  fi

  primera="$(printf "%s" "$salida" | head -n 1)"

  # Consola
  rellena "$nombre" 9; rellena "$esperado" 10; rellena "$obtenido" 10; rellena "$estado" 7; echo "$desc"
  [ "$obtenido" != "$ACEPTADO" ] && printf "         └─ %s\n" "$primera"

  # Reporte
  resumen+="| $nombre | $desc | $esperado | $obtenido | **$estado** |"$'\n'
  codigo_fuente="$(cat "$programa")"
  [ -z "$codigo_fuente" ] && codigo_fuente="(archivo vacío)"
  detalle+=$'\n'"#### $nombre: $desc"$'\n\n'
  detalle+="Programa \`$programa\`:"$'\n\n'
  detalle+='```'$'\n'"$codigo_fuente"$'\n''```'$'\n\n'
  detalle+="- **Esperado:** $esperado · **Obtenido:** $obtenido · **Resultado: $estado**"$'\n'
  detalle+="- **Salida de babyduck:** \`$primera\`"$'\n'
done < "$ESPERADOS"

total=$((pasan+fallan))
printf "\nResultado: %d pasan, %d fallan, de %d casos.\n" "$pasan" "$fallan" "$total"

{
  echo "# Resultados del test plan de BabyDuck"
  echo
  echo "Ejecución: $(date +%F). **$pasan de $total casos pasan** ($fallan fallan)."
  echo
  echo "## Resumen"
  echo
  echo "| Caso | Qué prueba | Esperado | Obtenido | Resultado |"
  echo "|---|---|---|---|---|"
  printf "%s" "$resumen"
  echo
  echo "## Programas de prueba"
  printf "%s" "$detalle"
} > "$REPORTE"
echo "Reporte con el código de cada programa: $REPORTE"

[ $fallan -eq 0 ]