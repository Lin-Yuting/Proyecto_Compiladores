/* ============================================================
 * semantica.cpp — Cubo semántico, Tabla de Variables,
 *                 Directorio de Funciones y puntos neurálgicos
 * ============================================================ */

#include "semantica.hpp"

#include <utility>

namespace semantica {

/* ---------------- Nombres para imprimir ---------------- */

std::string nombre(Tipo t)
{
  switch (t) {
    case Tipo::Int:      return "int";
    case Tipo::Float:    return "float";
    case Tipo::Bool:     return "bool";
    case Tipo::Void:     return "void";
    case Tipo::Programa: return "program";
    case Tipo::Error:    return "error";
  }
  return "?";
}

std::string simbolo(Operador op)
{
  switch (op) {
    case Operador::Suma:      return "+";
    case Operador::Resta:     return "-";
    case Operador::Mult:      return "*";
    case Operador::Div:       return "/";
    case Operador::Mayor:     return ">";
    case Operador::Menor:     return "<";
    case Operador::Diferente: return "!=";
    case Operador::Asigna:    return "=";
  }
  return "?";
}

namespace {

/* Rellena con espacios contando caracteres, no bytes (para "línea", "parámetro"). */
std::string col(const std::string& s, std::size_t ancho)
{
  std::size_t n = 0;
  for (unsigned char c : s)
    if ((c & 0xC0) != 0x80) ++n;
  return s + std::string(n < ancho ? ancho - n : 1, ' ');
}

/* ======================= 1. Cubo semántico =======================
   CUBO[izq][der][op]. Índices: int = 0, float = 1, bool = 2.
   En "=", izq es la variable destino y der el tipo de la expresión. */
constexpr Tipo I = Tipo::Int;
constexpr Tipo F = Tipo::Float;
constexpr Tipo B = Tipo::Bool;
constexpr Tipo E = Tipo::Error;

constexpr int N_OPERANDOS  = 3;
constexpr int N_OPERADORES = 8;

constexpr Tipo CUBO[N_OPERANDOS][N_OPERANDOS][N_OPERADORES] = {
  /*                       +  -  *  /  >  <  != =  */
  /* izq int   */ {
    /* der int   */      { I, I, I, F, B, B, B, I },
    /* der float */      { F, F, F, F, B, B, B, E },
    /* der bool  */      { E, E, E, E, E, E, E, E } },
  /* izq float */ {
    /* der int   */      { F, F, F, F, B, B, B, F },
    /* der float */      { F, F, F, F, B, B, B, F },
    /* der bool  */      { E, E, E, E, E, E, E, E } },
  /* izq bool  */ {
    /* der int   */      { E, E, E, E, E, E, E, E },
    /* der float */      { E, E, E, E, E, E, E, E },
    /* der bool  */      { E, E, E, E, E, E, E, E } },
};

/* Solo int, float y bool son operandos; void, program y error dan -1. */
int indice(Tipo t)
{
  switch (t) {
    case Tipo::Int:   return 0;
    case Tipo::Float: return 1;
    case Tipo::Bool:  return 2;
    default:          return -1;
  }
}

const Tipo OPERANDOS[N_OPERANDOS] = { Tipo::Int, Tipo::Float, Tipo::Bool };

const Operador OPERADORES[N_OPERADORES] = {
  Operador::Suma, Operador::Resta, Operador::Mult, Operador::Div,
  Operador::Mayor, Operador::Menor, Operador::Diferente, Operador::Asigna
};

} // namespace

Tipo CuboSemantico::resultado(Tipo izq, Tipo der, Operador op)
{
  int i = indice(izq), d = indice(der);
  if (i < 0 || d < 0) return Tipo::Error;
  return CUBO[i][d][static_cast<int>(op)];
}

Tipo CuboSemantico::resultado_unario(Operador op, Tipo t)
{
  if (op != Operador::Suma && op != Operador::Resta) return Tipo::Error;
  if (t == Tipo::Int || t == Tipo::Float) return t;
  return Tipo::Error;
}

void CuboSemantico::imprimir(std::ostream& os)
{
  os << "Cubo semántico (fila: operando izquierdo y derecho; columna: operador)\n"
     << "En '=' el izquierdo es la variable destino y el derecho la expresión.\n\n";

  os << col("izq", 7) << col("der", 7) << "|";
  for (Operador op : OPERADORES) os << ' ' << col(simbolo(op), 6);
  os << '\n' << std::string(15, '-') << '+' << std::string(7 * N_OPERADORES, '-') << '\n';

  for (Tipo izq : OPERANDOS)
    for (Tipo der : OPERANDOS) {
      os << col(nombre(izq), 7) << col(nombre(der), 7) << "|";
      for (Operador op : OPERADORES)
        os << ' ' << col(nombre(resultado(izq, der, op)), 6);
      os << '\n';
    }

  os << "\nOperador unario (+x, -x)\n";
  for (Tipo t : OPERANDOS)
    os << col(nombre(t), 7) << "->  " << nombre(resultado_unario(Operador::Resta, t)) << '\n';
}

/* ======================= 2. Tabla de Variables ======================= */

bool TablaVariables::agregar(const Variable& v)
{
  if (!vars_.emplace(v.nombre, v).second) return false;
  orden_.push_back(v.nombre);
  return true;
}

const Variable* TablaVariables::buscar(const std::string& nombre) const
{
  auto it = vars_.find(nombre);
  return it == vars_.end() ? nullptr : &it->second;
}

std::vector<const Variable*> TablaVariables::en_orden() const
{
  std::vector<const Variable*> lista;
  for (const auto& n : orden_) lista.push_back(&vars_.at(n));
  return lista;
}

/* ======================= 3. Directorio de Funciones ======================= */

Funcion* DirectorioFunciones::agregar(const std::string& nombre, Tipo tipo, Pos pos)
{
  auto [it, nueva] = funcs_.try_emplace(nombre, Funcion{nombre, tipo, {}, {}, pos});
  if (!nueva) return nullptr;
  orden_.push_back(nombre);
  return &it->second;   /* la dirección no cambia aunque el mapa crezca */
}

Funcion* DirectorioFunciones::buscar(const std::string& nombre)
{
  auto it = funcs_.find(nombre);
  return it == funcs_.end() ? nullptr : &it->second;
}

const Funcion* DirectorioFunciones::buscar(const std::string& nombre) const
{
  auto it = funcs_.find(nombre);
  return it == funcs_.end() ? nullptr : &it->second;
}

std::vector<const Funcion*> DirectorioFunciones::en_orden() const
{
  std::vector<const Funcion*> lista;
  for (const auto& n : orden_) lista.push_back(&funcs_.at(n));
  return lista;
}

void DirectorioFunciones::imprimir(std::ostream& os) const
{
  os << "== Directorio de Funciones ==\n"
     << col("nombre", 14) << col("tipo", 9) << col("parámetros", 22) << "variables\n";

  for (const Funcion* f : en_orden()) {
    std::string firma = "-";
    if (f->tipo != Tipo::Programa) {
      firma = "(";
      for (std::size_t i = 0; i < f->parametros.size(); ++i)
        firma += (i ? ", " : "") + nombre(f->parametros[i]);
      firma += ")";
    }
    os << col(f->nombre, 14) << col(nombre(f->tipo), 9) << col(firma, 22)
       << f->variables.tamano() << '\n';
  }

  for (const Funcion* f : en_orden()) {
    bool es_global = f->tipo == Tipo::Programa;
    os << "\n== Tabla de Variables: " << f->nombre << (es_global ? " (global)" : "") << " ==\n";
    if (f->variables.tamano() == 0) { os << "(vacía)\n"; continue; }

    os << col("nombre", 14) << col("tipo", 9) << col("clase", 12) << "línea\n";
    for (const Variable* v : f->variables.en_orden()) {
      std::string clase = es_global ? "global" : (v->parametro ? "parámetro" : "local");
      os << col(v->nombre, 14) << col(nombre(v->tipo), 9) << col(clase, 12)
         << v->pos.linea << '\n';
    }
  }
}

/* ======================= 4. Puntos neurálgicos ======================= */

Funcion& Contexto::global()
{
  Funcion* g = dir_func.buscar(programa_);
  if (!g) throw std::logic_error("el Directorio de Funciones no se ha creado");
  return *g;
}

Funcion& Contexto::actual()
{
  if (!actual_) throw std::logic_error("no hay función actual");
  return *actual_;
}

std::string Contexto::ambito() const
{
  if (actual_ && actual_->tipo != Tipo::Programa) return "la función " + actual_->nombre;
  return "el ámbito global";
}

/* NP1  program id
   Crea el Directorio de Funciones, da de alta el programa (tipo program)
   con su tabla de variables global, y lo hace la función actual. */
TipoDir Contexto::tipo_dir(Tipo t)
{
  switch (t) {
    case Tipo::Float: return TipoDir::Float;
    case Tipo::Bool:  return TipoDir::Bool;
    default:          return TipoDir::Int;
  }
}

int Contexto::direccion(Segmento s, Tipo t, Pos p)
{
  try {
    return mem.asignar(s, tipo_dir(t));
  } catch (const std::out_of_range& e) {
    throw ErrorSemantico(e.what(), p);
  }
}

void Contexto::np1_inicio_programa(const std::string& id, Pos p)
{
  dir_func = DirectorioFunciones{};
  mem = MemoriaVirtual{};
  programa_ = id;
  pendientes_.clear();
  actual_ = dir_func.agregar(id, Tipo::Programa, p);
}

/* NP2  cada id de una declaración  var id, id, id : type ;
   El tipo llega después de los ids, así que se guardan pendientes. */
void Contexto::np2_id_pendiente(const std::string& id, Pos p)
{
  pendientes_.push_back({id, p});
}

/* NP3  type de una declaración de variables
   Da de alta los ids pendientes en la tabla de la función actual.
   Validación: variable doblemente declarada en el mismo ámbito
   (incluye una variable local con el nombre de un parámetro). */
void Contexto::np3_alta_variables(Tipo tipo)
{
  std::vector<Pendiente> ids = std::move(pendientes_);
  pendientes_.clear();

  for (const Pendiente& v : ids) {
    if (const Variable* previa = actual().variables.buscar(v.id))
      throw ErrorSemantico("variable '" + v.id + "' doblemente declarada en " + ambito() +
                           " (ya estaba declarada" + (previa->parametro ? " como parámetro" : "") +
                           " en la línea " + std::to_string(previa->pos.linea) + ")", v.pos);
    /* Dirección virtual: global en el programa, local en una función. */
    Segmento seg = actual().tipo == Tipo::Programa ? Segmento::Global : Segmento::Local;
    actual().variables.agregar({v.id, tipo, false, v.pos, direccion(seg, tipo, v.pos)});
  }
}

/* NP4  void | type antes del id de la función
   Guarda el tipo de retorno para NP5. */
void Contexto::np4_tipo_retorno(Tipo tipo)
{
  tipo_retorno_ = tipo;
}

/* NP5  id de la función
   Da de alta la función en el Directorio con su tipo de retorno y una
   tabla de variables nueva, y la hace la función actual.
   Validación: función doblemente declarada (o con el nombre del programa). */
void Contexto::np5_inicio_funcion(const std::string& id, Pos p)
{
  if (const Funcion* previa = dir_func.buscar(id)) {
    if (previa->tipo == Tipo::Programa)
      throw ErrorSemantico("función '" + id + "' doblemente declarada: ese id es el nombre del programa", p);
    throw ErrorSemantico("función '" + id + "' doblemente declarada (ya estaba declarada en la línea " +
                         std::to_string(previa->pos.linea) + ")", p);
  }
  actual_ = dir_func.agregar(id, tipo_retorno_, p);   /* tiene_return empieza en false */

  /* Cada función empieza sus locales y temporales desde la base. */
  mem.reiniciar_locales();
  /* Una función int/float deja su valor en una dirección global (dir_retorno).
     La escribe el return (NP42) y quien llama la copia a un temporal (NP41).
     Es global para que el valor siga ahí cuando ENDFUNC/RETURN libera la memoria. */
  if (tipo_retorno_ != Tipo::Void)
    actual_->dir_retorno = direccion(Segmento::Global, tipo_retorno_, p);
}

/* NP6  id : type  de un parámetro
   Lo da de alta en la tabla de la función actual y agrega su tipo a la firma.
   Validación: parámetro doblemente declarado. */
void Contexto::np6_alta_parametro(const std::string& id, Tipo tipo, Pos p)
{
  if (const Variable* previa = actual().variables.buscar(id))
    throw ErrorSemantico("parámetro '" + id + "' doblemente declarado en " + ambito() +
                         " (ya estaba declarado en la línea " + std::to_string(previa->pos.linea) + ")", p);
  actual().variables.agregar({id, tipo, true, p, direccion(Segmento::Local, tipo, p)});
  actual().parametros.push_back(tipo);
}

/* NP7  ] ;  al cerrar la función
   Regresa al ámbito global. La tabla de la función se conserva en el
   Directorio para las siguientes etapas. */
void Contexto::np7_fin_funcion()
{
  /* Guarda cuánta memoria local y temporal usó la función (para el ERA). */
  actual().variables_usadas = mem.usados(Segmento::Local);
  actual().temporales_usados = mem.usados(Segmento::Temporal);
  actual_ = &global();
}

/* NP8  end
   El Directorio y las tablas quedan completos. */
void Contexto::np8_fin_programa()
{
  pendientes_.clear();
  actual_ = &global();
  /* Memoria del programa: variables globales y temporales de main. */
  global().variables_usadas = mem.usados(Segmento::Global);
  global().temporales_usados = mem.usados(Segmento::Temporal);
}

const Variable* Contexto::buscar_variable(const std::string& id) const
{
  if (actual_)
    if (const Variable* v = actual_->variables.buscar(id)) return v;
  if (const Funcion* g = dir_func.buscar(programa_))
    return g->variables.buscar(id);
  return nullptr;
}

} // namespace semantica
