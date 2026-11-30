/* ============================================================
 * cuadruplos.cpp — Pilas, fila de cuádruplos y puntos neurálgicos
 *                  NP9–NP42 de Baby_Duck
 * ============================================================ */

#include "cuadruplos.hpp"

namespace semantica {

/* ---------------- Operadores de los cuádruplos ---------------- */

/* Los 8 primeros de OpCuadruplo están en el mismo orden que Operador. */
OpCuadruplo a_cuadruplo(Operador op) { return static_cast<OpCuadruplo>(op); }
Operador a_cubo(OpCuadruplo op) { return static_cast<Operador>(op); }

std::string simbolo(OpCuadruplo op)
{
  switch (op) {
    case OpCuadruplo::Neg:        return "NEG";
    case OpCuadruplo::Print:      return "PRINT";
    case OpCuadruplo::Read:       return "READ";
    case OpCuadruplo::FondoFalso: return "(";
    case OpCuadruplo::Goto:       return "GOTO";
    case OpCuadruplo::GotoF:      return "GOTOF";
    case OpCuadruplo::Era:        return "ERA";
    case OpCuadruplo::Param:      return "PARAM";
    case OpCuadruplo::Gosub:      return "GOSUB";
    case OpCuadruplo::EndFunc:    return "ENDFUNC";
    case OpCuadruplo::End:        return "END";
    case OpCuadruplo::Return:     return "RETURN";
    default:                      return simbolo(a_cubo(op));   /* + - * / > < != = */
  }
}

namespace {

/* Rellena con espacios contando caracteres, no bytes (para "—"). */
std::string col(const std::string& s, std::size_t ancho)
{
  std::size_t n = 0;
  for (unsigned char c : s)
    if ((c & 0xC0) != 0x80) ++n;
  return s + std::string(n < ancho ? ancho - n : 1, ' ');
}

/* Una casilla del cuádruplo: el número, o el nombre si no hay número. */
std::string casilla(int valor, const std::string& nombre)
{
  if (valor >= 0) return std::to_string(valor);
  return nombre.empty() ? "—" : nombre;
}

std::string o_guion(const std::string& s) { return s.empty() ? "—" : s; }

} // namespace

/* ---------------- Operaciones de las pilas y la fila ---------------- */

void GeneradorCuadruplos::meter(int dir, const std::string& nombre, Tipo tipo)
{
  pilaO_.push({dir, nombre});
  pTipos_.push(tipo);
}

GeneradorCuadruplos::Operando GeneradorCuadruplos::sacar(Tipo& tipo)
{
  if (pilaO_.empty()) throw std::logic_error("PilaO vacía");
  Operando o = pilaO_.top();
  tipo = pTipos_.top();
  pilaO_.pop();
  pTipos_.pop();
  return o;
}

/* Temporal nuevo: dirección del segmento temporal de su tipo. */
GeneradorCuadruplos::Operando GeneradorCuadruplos::nuevo_temporal(Tipo tipo, Pos p)
{
  return {sem_.direccion(Segmento::Temporal, tipo, p), "t" + std::to_string(++temporales_)};
}

int GeneradorCuadruplos::constante(const std::string& valor, TipoDir t, Pos p)
{
  try {
    return sem_.mem.constante(valor, t);
  } catch (const std::out_of_range& e) {
    throw ErrorSemantico(e.what(), p);
  }
}

/* Agregar al final de la fila */
void GeneradorCuadruplos::agregar(OpCuadruplo op, int izq, const std::string& nizq,
                                  int der, const std::string& nder,
                                  int res, const std::string& nres)
{
  fila_.push_back({op, izq, der, res, nizq, nder, nres});
}

/* Rellenar el salto pendiente del cuádruplo número cuad. */
void GeneradorCuadruplos::rellenar(int cuad, int destino)
{
  fila_.at(cuad - 1).res = destino;
  fila_.at(cuad - 1).nres = std::to_string(destino);
}

bool GeneradorCuadruplos::arriba_es(std::initializer_list<OpCuadruplo> ops) const
{
  if (pOper_.empty()) return false;
  for (OpCuadruplo op : ops)
    if (pOper_.top() == op) return true;
  return false;
}

bool GeneradorCuadruplos::pilas_vacias() const
{
  return pilaO_.empty() && pTipos_.empty() && pOper_.empty() &&
         pSaltos_.empty() && pLlamadas_.empty();
}

/* Rutina "generar cuádruplo":
   1. saca el operador   2. saca derecho e izquierdo   3. consulta el cubo
   4. crea un temporal   5. agrega el cuádruplo        6. mete el temporal */
void GeneradorCuadruplos::generar(Pos p)
{
  OpCuadruplo op = pOper_.top();
  pOper_.pop();
  Tipo td, ti;
  Operando der = sacar(td);
  Operando izq = sacar(ti);

  Tipo tipo = CuboSemantico::resultado(ti, td, a_cubo(op));
  if (tipo == Tipo::Error)
    throw ErrorSemantico("tipos incompatibles: " + nombre(ti) + " " + simbolo(op) +
                         " " + nombre(td), p);

  Operando t = nuevo_temporal(tipo, p);
  agregar(op, izq.dir, izq.nombre, der.dir, der.nombre, t.dir, t.nombre);
  meter(t.dir, t.nombre, tipo);
}

/* ======================= Expresiones ======================= */

/* NP9  id en FACTOR: debe ser una variable declarada (local o global). */
void GeneradorCuadruplos::np9_operando_id(const std::string& id, Pos p)
{
  const Variable* v = sem_.buscar_variable(id);
  if (!v) throw ErrorSemantico("variable '" + id + "' no declarada", p);
  meter(v->dir, id, v->tipo);
}

/* NP10  constante en FACTOR: su dirección en la tabla de constantes. */
void GeneradorCuadruplos::np10_operando_cte(const std::string& valor, Tipo tipo)
{
  meter(constante(valor, Contexto::tipo_dir(tipo), Pos{}), valor, tipo);
}

/* NP11  después del operando con signo: -x genera NEG; +x no genera nada. */
void GeneradorCuadruplos::np11_signo(Operador signo, Pos p)
{
  if (signo != Operador::Resta) return;
  Tipo t;
  Operando o = sacar(t);
  Tipo tipo = CuboSemantico::resultado_unario(signo, t);
  if (tipo == Tipo::Error)
    throw ErrorSemantico("tipos incompatibles: - " + nombre(t), p);
  Operando r = nuevo_temporal(tipo, p);
  agregar(OpCuadruplo::Neg, o.dir, o.nombre, -1, "", r.dir, r.nombre);
  meter(r.dir, r.nombre, tipo);
}

/* NP12  + o - a POper */
void GeneradorCuadruplos::np12_suma_resta(Operador op) { pOper_.push(a_cuadruplo(op)); }

/* NP13  * o / a POper */
void GeneradorCuadruplos::np13_mult_div(Operador op) { pOper_.push(a_cuadruplo(op)); }

/* NP14  después de cada FACTOR: si arriba hay * o /, genera. */
void GeneradorCuadruplos::np14_fin_factor(Pos p)
{
  if (arriba_es({OpCuadruplo::Mult, OpCuadruplo::Div})) generar(p);
}

/* NP15  después de cada TÉRMINO: si arriba hay + o -, genera. */
void GeneradorCuadruplos::np15_fin_termino(Pos p)
{
  if (arriba_es({OpCuadruplo::Suma, OpCuadruplo::Resta})) generar(p);
}

/* NP16  > < != a POper */
void GeneradorCuadruplos::np16_relacional(Operador op) { pOper_.push(a_cuadruplo(op)); }

/* NP17  después de la segunda EXP: si arriba hay un relacional, genera (bool). */
void GeneradorCuadruplos::np17_fin_relacional(Pos p)
{
  if (arriba_es({OpCuadruplo::Mayor, OpCuadruplo::Menor, OpCuadruplo::Diferente})) generar(p);
}

/* NP18  ( : fondo falso a POper */
void GeneradorCuadruplos::np18_abre_parentesis() { pOper_.push(OpCuadruplo::FondoFalso); }

/* NP19  ) : saca el fondo falso */
void GeneradorCuadruplos::np19_cierra_parentesis()
{
  if (!arriba_es({OpCuadruplo::FondoFalso})) throw std::logic_error("falta el fondo falso en POper");
  pOper_.pop();
}

/* ======================= Estatutos lineales ======================= */

/* NP20  id de ASSIGN: se guarda; todavía no se sabe si es asignación o llamada. */
void GeneradorCuadruplos::np20_id_estatuto(const std::string& id, Pos p)
{
  id_estatuto_ = id;
  pos_estatuto_ = p;
  id_llamada_ = id;
  pos_llamada_ = p;
}

/* NP21  = : el id guardado debe ser una variable; id, su tipo y = a las pilas.
   (cambia con return) Antes, dentro de una función int/float su propio
   nombre era su valor de retorno (fib_n = ...). Ahora el valor se regresa
   con return, así que asignar al nombre de una función es error. */
void GeneradorCuadruplos::np21_asignacion()
{
  const std::string& id = id_estatuto_;
  const Variable* v = sem_.buscar_variable(id);
  if (!v) {
    const Funcion* f = sem_.dir_func.buscar(id);
    if (f && f->tipo != Tipo::Programa)
      throw ErrorSemantico("'" + id + "' es una función: su valor se regresa con return, no con =",
                           pos_estatuto_);
    throw ErrorSemantico("variable '" + id + "' no declarada", pos_estatuto_);
  }
  meter(v->dir, id, v->tipo);
  pOper_.push(OpCuadruplo::Asigna);
}

/* NP22  después de EXPRESIÓN: valida cubo(tipo del id, tipo del resultado, =)
   y genera (=, resultado, —, id). */
void GeneradorCuadruplos::np22_fin_asignacion()
{
  Tipo tv, td;
  Operando valor = sacar(tv);
  pOper_.pop();                       /* el = */
  Operando destino = sacar(td);

  if (CuboSemantico::resultado(td, tv, Operador::Asigna) == Tipo::Error)
    throw ErrorSemantico("no se puede asignar " + nombre(tv) + " a la variable '" +
                         destino.nombre + "' de tipo " + nombre(td), pos_estatuto_);

  agregar(OpCuadruplo::Asigna, valor.dir, valor.nombre, -1, "", destino.dir, destino.nombre);
}

/* NP23  después de cada EXPRESIÓN de print: genera (PRINT, —, —, resultado). */
void GeneradorCuadruplos::np23_print_expresion()
{
  Tipo t;
  Operando o = sacar(t);
  agregar(OpCuadruplo::Print, -1, "", -1, "", o.dir, o.nombre);
}

/* NP24  después de cada cte.string de print: genera (PRINT, —, —, "texto"). */
void GeneradorCuadruplos::np24_print_letrero(const std::string& texto)
{
  agregar(OpCuadruplo::Print, -1, "", -1, "", constante(texto, TipoDir::String, Pos{}), texto);
}

/* NP25  id de read: debe ser una variable; genera (READ, —, —, id). */
void GeneradorCuadruplos::np25_read(const std::string& id, Pos p)
{
  const Variable* v = sem_.buscar_variable(id);
  if (!v) throw ErrorSemantico("variable '" + id + "' no declarada", p);
  agregar(OpCuadruplo::Read, -1, "", -1, "", v->dir, id);
}

/* ======================= Programa y funciones ======================= */

/* NP26  program id : el primer cuádruplo salta a main (se rellena en NP27). */
void GeneradorCuadruplos::np26_goto_main()
{
  agregar(OpCuadruplo::Goto, -1, "", -1, "", -1, "");
  pSaltos_.push(static_cast<int>(fila_.size()));
}

/* NP27  main : rellena el GOTO del cuádruplo 1; main empieza sus temporales. */
void GeneradorCuadruplos::np27_inicio_main()
{
  int c = pSaltos_.top();
  pSaltos_.pop();
  rellenar(c, siguiente());
  sem_.mem.reiniciar_locales();
}

/* NP28  end : genera END. */
void GeneradorCuadruplos::np28_fin_programa()
{
  agregar(OpCuadruplo::End, -1, "", -1, "", -1, "");
}

/* NP29  antes de BODY de una función: su cuerpo empieza en el siguiente cuádruplo. */
void GeneradorCuadruplos::np29_inicio_cuerpo()
{
  sem_.actual().cuad_inicio = siguiente();
}

/* NP30  ] : (cambia con return) una función int/float debe tener al menos
   un return; luego genera ENDFUNC. El ENDFUNC se sigue generando porque
   las funciones void (y los caminos sin return) terminan con él. */
void GeneradorCuadruplos::np30_endfunc()
{
  const Funcion& f = sem_.actual();
  if (f.tipo != Tipo::Void && !f.tiene_return)
    throw ErrorSemantico("la función '" + f.nombre + "' es de tipo " + nombre(f.tipo) +
                         " y no tiene return", f.pos);
  agregar(OpCuadruplo::EndFunc, -1, "", -1, "", -1, "");
}

/* ======================= Condicionales y ciclos ======================= */

/* NP31 y NP35: la condición debe ser bool; GOTOF pendiente a PSaltos. */
void GeneradorCuadruplos::gotof(const std::string& estatuto, Pos p)
{
  Tipo t;
  Operando c = sacar(t);
  if (t != Tipo::Bool)
    throw ErrorSemantico("la condición del " + estatuto + " debe ser bool, no " + nombre(t), p);
  agregar(OpCuadruplo::GotoF, c.dir, c.nombre, -1, "", -1, "");
  pSaltos_.push(static_cast<int>(fila_.size()));
}

/* NP31  if ( EXPRESIÓN ) */
void GeneradorCuadruplos::np31_gotof_if(Pos p) { gotof("if", p); }

/* NP32  else : GOTO pendiente; el GOTOF salta aquí, al inicio del else. */
void GeneradorCuadruplos::np32_else()
{
  agregar(OpCuadruplo::Goto, -1, "", -1, "", -1, "");
  int falso = pSaltos_.top();
  pSaltos_.pop();
  pSaltos_.push(static_cast<int>(fila_.size()));
  rellenar(falso, siguiente());
}

/* NP33  fin del if : el salto pendiente (GOTOF sin else, o GOTO del else)
   va al cuádruplo que sigue. */
void GeneradorCuadruplos::np33_fin_if()
{
  int c = pSaltos_.top();
  pSaltos_.pop();
  rellenar(c, siguiente());
}

/* NP34  while : guarda a dónde regresa el ciclo. */
void GeneradorCuadruplos::np34_inicio_while()
{
  pSaltos_.push(siguiente());
}

/* NP35  while ( EXPRESIÓN ) */
void GeneradorCuadruplos::np35_gotof_while(Pos p) { gotof("while", p); }

/* NP36  fin del while : GOTO al regreso; el GOTOF sale al cuádruplo que sigue. */
void GeneradorCuadruplos::np36_fin_while()
{
  int falso = pSaltos_.top();
  pSaltos_.pop();
  int regreso = pSaltos_.top();
  pSaltos_.pop();
  agregar(OpCuadruplo::Goto, -1, "", -1, "", regreso, std::to_string(regreso));
  rellenar(falso, siguiente());
}

/* ======================= Llamadas a funciones ======================= */

/* NP37  id en FACTOR: se guarda; si sigue "(", es una llamada. */
void GeneradorCuadruplos::np37_id_factor(const std::string& id, Pos p)
{
  id_llamada_ = id;
  pos_llamada_ = p;
}

/* NP38  ( : la función debe existir; ERA y fondo falso (los argumentos son
   expresiones aparte de la expresión de afuera). */
void GeneradorCuadruplos::np38_inicio_llamada()
{
  const Funcion* f = sem_.dir_func.buscar(id_llamada_);
  if (!f || f->tipo == Tipo::Programa)
    throw ErrorSemantico("función '" + id_llamada_ + "' no declarada", pos_llamada_);
  agregar(OpCuadruplo::Era, -1, "", -1, "", -1, f->nombre);
  pLlamadas_.push({f, 0, pos_llamada_});
  pOper_.push(OpCuadruplo::FondoFalso);
}

/* NP39  después de cada argumento: valida su tipo contra el parámetro k
   y genera (PARAM, argumento, —, k). */
void GeneradorCuadruplos::np39_parametro(Pos p)
{
  Tipo t;
  Operando a = sacar(t);
  Llamada& l = pLlamadas_.top();
  ++l.k;
  int n = static_cast<int>(l.f->parametros.size());
  if (l.k > n)
    throw ErrorSemantico("la función '" + l.f->nombre + "' recibe " + std::to_string(n) +
                         " parámetro(s) y se le pasan más", p);
  Tipo tp = l.f->parametros[l.k - 1];
  if (CuboSemantico::resultado(tp, t, Operador::Asigna) == Tipo::Error)
    throw ErrorSemantico("el argumento " + std::to_string(l.k) + " de '" + l.f->nombre +
                         "' debe ser " + nombre(tp) + ", no " + nombre(t), p);
  agregar(OpCuadruplo::Param, a.dir, a.nombre, -1, "", l.k, "par" + std::to_string(l.k));
}

/* NP40  ) : número de argumentos completo; GOSUB al inicio de la función. */
void GeneradorCuadruplos::np40_fin_llamada()
{
  Llamada l = pLlamadas_.top();
  pLlamadas_.pop();
  int n = static_cast<int>(l.f->parametros.size());
  if (l.k != n)
    throw ErrorSemantico("la función '" + l.f->nombre + "' recibe " + std::to_string(n) +
                         " parámetro(s) y se le pasaron " + std::to_string(l.k), l.pos);
  pOper_.pop();                       /* el fondo falso de NP38 */
  agregar(OpCuadruplo::Gosub, -1, l.f->nombre, -1, "", l.f->cuad_inicio,
          std::to_string(l.f->cuad_inicio));
  ultima_llamada_ = l.f;
}

/* NP41  llamada dentro de una expresión: copia el valor de retorno a un
   temporal (otra llamada podría cambiarlo) y lo mete a PilaO. */
void GeneradorCuadruplos::np41_resultado_llamada(Pos p)
{
  const Funcion* f = ultima_llamada_;
  if (f->tipo == Tipo::Void)
    throw ErrorSemantico("la función '" + f->nombre + "' es void: no regresa un valor", p);
  Operando t = nuevo_temporal(f->tipo, p);
  agregar(OpCuadruplo::Asigna, f->dir_retorno, f->nombre, -1, "", t.dir, t.nombre);
  meter(t.dir, t.nombre, f->tipo);
}

/* ======================= Return ======================= */

/* NP42  return EXPRESIÓN : saca el resultado y su tipo.
   Validaciones: el return va dentro de una función (no en main), la función
   no es void, y cubo(tipo de la función, tipo del resultado, =) no es error.
   Genera (RETURN, resultado, —, dir_retorno). En la máquina virtual,
   RETURN copia el valor a dir_retorno y sale de la función (como ENDFUNC). */
void GeneradorCuadruplos::np42_return(Pos p)
{
  Tipo t;
  Operando valor = sacar(t);
  Funcion& f = sem_.actual();

  if (f.tipo == Tipo::Programa)
    throw ErrorSemantico("return solo se usa dentro de una función, no en main", p);
  if (f.tipo == Tipo::Void)
    throw ErrorSemantico("la función '" + f.nombre + "' es void: no puede regresar un valor", p);
  if (CuboSemantico::resultado(f.tipo, t, Operador::Asigna) == Tipo::Error)
    throw ErrorSemantico("la función '" + f.nombre + "' es de tipo " + nombre(f.tipo) +
                         " y no puede regresar " + nombre(t), p);

  agregar(OpCuadruplo::Return, valor.dir, valor.nombre, -1, "", f.dir_retorno, f.nombre);
  f.tiene_return = true;
}

/* ---------------- Desplegar ---------------- */

void GeneradorCuadruplos::imprimir(std::ostream& os) const
{
  os << "== Fila de cuádruplos ==\n"
     << col("#", 5) << col("operador", 9) << col("izq", 11) << col("der", 11) << col("res", 11)
     << "(con nombres)\n";

  for (std::size_t i = 0; i < fila_.size(); ++i) {
    const Cuadruplo& q = fila_[i];
    os << col(std::to_string(i + 1), 5) << col(simbolo(q.op), 9)
       << col(casilla(q.izq, q.nizq), 11) << col(casilla(q.der, q.nder), 11)
       << col(casilla(q.res, q.nres), 11)
       << "(" << simbolo(q.op) << ", " << o_guion(q.nizq) << ", " << o_guion(q.nder)
       << ", " << o_guion(q.nres) << ")\n";
  }
  if (fila_.empty()) os << "(vacía)\n";
}

void GeneradorCuadruplos::imprimir_memoria(std::ostream& os) const
{
  MemoriaVirtual::imprimir_distribucion(os);

  os << "\n== Direcciones de variables ==\n"
     << col("función", 14) << col("variable", 14) << col("tipo", 8) << "dirección\n";
  for (const Funcion* f : sem_.dir_func.en_orden()) {
    for (const Variable* v : f->variables.en_orden())
      os << col(f->nombre, 14) << col(v->nombre, 14) << col(nombre(v->tipo), 8) << v->dir << '\n';
    if (f->dir_retorno >= 0)
      os << col(f->nombre, 14) << col("(retorno)", 14) << col(nombre(f->tipo), 8)
         << f->dir_retorno << '\n';
  }

  os << '\n';
  sem_.mem.imprimir_constantes(os);

  os << "\n== Recursos por función (ERA) ==\n"
     << col("función", 18) << col("inicio", 8) << col("var int", 9) << col("var float", 11)
     << col("temp int", 10) << col("temp float", 12) << "temp bool\n";
  for (const Funcion* f : sem_.dir_func.en_orden()) {
    bool prog = f->tipo == Tipo::Programa;
    os << col(f->nombre + (prog ? " (main)" : ""), 18)
       << col(prog ? "—" : std::to_string(f->cuad_inicio), 8)
       << col(std::to_string(f->variables_usadas.ints), 9)
       << col(std::to_string(f->variables_usadas.floats), 11)
       << col(std::to_string(f->temporales_usados.ints), 10)
       << col(std::to_string(f->temporales_usados.floats), 12)
       << f->temporales_usados.bools << '\n';
  }
}

} // namespace semantica
