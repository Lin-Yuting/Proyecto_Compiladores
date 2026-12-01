/* ============================================================
 * maquina_virtual.cpp — Unidad de ejecución y control, gestor de
 *                       memoria y entrada/salida de BabyDuck
 * ============================================================ */

#include "maquina_virtual.hpp"

#include <algorithm>
#include <istream>
#include <ostream>
#include <sstream>

namespace vm {

namespace {

/* Reserva n direcciones seguidas desde base, todas con el valor inicial. */
void reservar(Memoria& m, int base, int n, const Valor& inicial)
{
  for (int i = 0; i < n; ++i) m[base + i] = inicial;
}

/* quita las comillas de las letras "hola" -> hola */
std::string sin_comillas(const std::string& s)
{
  if (s.size() >= 2 && s.front() == '"' && s.back() == '"') return s.substr(1, s.size() - 2);
  return s;
}

const char* nombre_codigo(int op)
{
  static const char* nombres[] = {"+", "-", "*", "/", ">", "<", "!=", "=", "NEG", "PRINT", "READ",
                                  "(", "GOTO", "GOTOF", "ERA", "PARAM", "GOSUB", "ENDFUNC", "END",
                                  "RETURN"};
  return (op >= SUMA && op <= RETURN) ? nombres[op] : "?";
}

} // namespace

/* ---------------- Carga la memoria global, constantes y main ---------------- */

MaquinaVirtual::MaquinaVirtual(const Programa& prog, std::istream& entrada, std::ostream& salida,
                               std::ostream* traza)
  : prog_(prog), entrada_(entrada), salida_(salida), traza_(traza)
{
  const Funcion& programa = prog_.funciones.at(0);

  /* Memoria global: las globales y la dir_retorno de cada función int/float. */
  reservar(global_, GLOBAL_INT, programa.variables.ints, Valor(0));
  reservar(global_, GLOBAL_FLOAT, programa.variables.floats, Valor(0.0));

  /* Memoria de constantes: cada constante con su dirección como llave. */
  for (const Constante& c : prog_.constantes) {
    if (c.tipo == "int")        constantes_[c.dir] = Valor(std::stoi(c.valor));
    else if (c.tipo == "float") constantes_[c.dir] = Valor(std::stod(c.valor));
    else                        constantes_[c.dir] = Valor(std::string(sin_comillas(c.valor)));
  }

  /* main corre con la memoria activa: solo sus temporales (sus variables son las globales). */
  activa_ = crear_memoria(Recursos{}, programa.temporales);
  funcion_activa_ = 0;
}

[[noreturn]] void MaquinaVirtual::error(const std::string& msg) const
{
  throw ErrorEjecucion(msg, ip_);
}

/* ---------------- Gestor de memoria ---------------- */

/* Memoria de una función: reserva cada dirección que pide su ERA, en 0. */
Memoria MaquinaVirtual::crear_memoria(const Recursos& locales, const Recursos& temporales) const
{
  Memoria m;
  reservar(m, LOCAL_INT, locales.ints, Valor(0));
  reservar(m, LOCAL_FLOAT, locales.floats, Valor(0.0));
  reservar(m, TEMP_INT, temporales.ints, Valor(0));
  reservar(m, TEMP_FLOAT, temporales.floats, Valor(0.0));
  reservar(m, TEMP_BOOL, temporales.bools, Valor(false));
  return m;
}

/* La dirección dice en qué memoria buscar; dentro de ella, la dirección es la llave. */
Valor& MaquinaVirtual::celda(int dir, Memoria& local)
{
  Memoria* m = nullptr;
  if (dir >= GLOBAL_INT && dir < LOCAL_INT)        m = &global_;      /* 1000–2999 */
  else if (dir >= LOCAL_INT && dir < CONST_INT)    m = &local;        /* 3000–7999 */
  else if (dir >= CONST_INT && dir < FIN_MAPA)     m = &constantes_;  /* 8000–10999 */
  else error("la dirección " + std::to_string(dir) + " está fuera del mapa de memoria");

  auto it = m->find(dir);
  if (it == m->end())
    error("la dirección " + std::to_string(dir) + " no está reservada en la memoria");
  return it->second;
}

/* ENDFUNC y RETURN: libera la memoria activa y despierta la dormida del tope. */
int MaquinaVirtual::salir_de_funcion(const char* codigo)
{
  if (dormidas_.empty()) error(std::string(codigo) + " sin una llamada activa");
  MemoriaDormida& d = dormidas_.top();
  if (traza_)
    *traza_ << "[" << ip_ << "] " << codigo << ": libera la memoria de " << nombre(funcion_activa_)
            << ' ' << texto(activa_) << ", despierta la de " << nombre(d.funcion)
            << " y regresa al " << d.regreso << "; dormidas: " << dormidas_.size() - 1
            << "; global " << texto(global_) << '\n';
  activa_ = std::move(d.memoria);
  funcion_activa_ = d.funcion;
  int regreso = d.regreso;
  dormidas_.pop();
  return regreso;
}

/* ---------------- Operaciones ---------------- */

double MaquinaVirtual::numero(const Valor& v) const
{
  if (auto p = std::get_if<int>(&v)) return *p;
  if (auto p = std::get_if<double>(&v)) return *p;
  if (auto p = std::get_if<bool>(&v)) return *p ? 1 : 0;
  error("un letrero no se puede usar como número");
}

int MaquinaVirtual::entero(const Valor& v) const
{
  if (auto p = std::get_if<int>(&v)) return *p;
  error("se esperaba un valor int");
}

/* El destino conserva su tipo: int -> float se convierte (cubo semántico). */
void MaquinaVirtual::asignar(Valor& destino, const Valor& origen) const
{
  if (std::holds_alternative<int>(destino))         destino = entero(origen);
  else if (std::holds_alternative<double>(destino)) destino = numero(origen);
  else if (std::holds_alternative<bool>(destino))   destino = (numero(origen) != 0);
  else                                              destino = std::get<std::string>(origen);
}

/* + - * / > < != : el tipo del resultado es el del temporal que lo recibe. */
void MaquinaVirtual::operar(const Cuadruplo& q)
{
  const Valor& a = celda(q.izq);
  const Valor& b = celda(q.der);
  Valor& r = celda(q.res);

  if (std::holds_alternative<int>(r)) {          /* int op int */
    int x = entero(a), y = entero(b);
    switch (q.op) {
      case SUMA:  r = x + y; return;
      case RESTA: r = x - y; return;
      case MULT:  r = x * y; return;
      default: error("operación entera inválida");
    }
  }

  double x = numero(a), y = numero(b);
  switch (q.op) {
    case SUMA:      r = x + y; break;
    case RESTA:     r = x - y; break;
    case MULT:      r = x * y; break;
    case DIV:
      if (y == 0) error("división entre cero");
      r = x / y;
      break;
    case MAYOR:     r = (x > y); break;
    case MENOR:     r = (x < y); break;
    case DIFERENTE: r = (x != y); break;
    default: error("operación inválida");
  }
}

void MaquinaVirtual::imprimir(const Valor& v)
{
  if (auto p = std::get_if<int>(&v))              salida_ << *p;
  else if (auto p = std::get_if<double>(&v))      salida_ << *p;
  else if (auto p = std::get_if<bool>(&v))        salida_ << (*p ? "verdadero" : "falso");
  else                                            salida_ << std::get<std::string>(v);
  salida_ << '\n';
}

void MaquinaVirtual::leer(Valor& destino)
{
  std::string dato;
  if (!(entrada_ >> dato)) error("read: no hay más datos de entrada");
  bool es_int = std::holds_alternative<int>(destino);
  std::size_t usados = 0;
  try {
    if (es_int) destino = std::stoi(dato, &usados);
    else destino = std::stod(dato, &usados);
  } catch (const std::exception&) {
    usados = 0;
  }
  if (usados == 0 || usados != dato.size())
    error(std::string("read esperaba un ") + (es_int ? "int" : "float") + " y recibió '" + dato + "'");
}

/* ---------------- Traza ---------------- */

std::string MaquinaVirtual::texto(const Valor& v) const
{
  std::ostringstream os;
  if (auto p = std::get_if<int>(&v)) os << *p;
  else if (auto p = std::get_if<double>(&v)) os << *p;
  else if (auto p = std::get_if<bool>(&v)) os << (*p ? "verdadero" : "falso");
  else os << '"' << std::get<std::string>(v) << '"';
  return os.str();
}

/* {3000=3, 3001=4, 5000=7} ordenado por dirección */
std::string MaquinaVirtual::texto(const Memoria& m) const
{
  std::vector<int> dirs;
  for (const auto& par : m) dirs.push_back(par.first);
  std::sort(dirs.begin(), dirs.end());

  std::ostringstream os;
  os << '{';
  for (std::size_t i = 0; i < dirs.size(); ++i) {
    os << (i ? ", " : "") << dirs[i] << '=' << texto(m.at(dirs[i]));
  }
  os << '}';
  return os.str();
}

/* ---------------- Unidad de ejecución y control ---------------- */

void MaquinaVirtual::ejecutar()
{
  const int n = static_cast<int>(prog_.cuadruplos.size());
  ip_ = 1;

  for (;;) {
    if (ip_ < 1 || ip_ > n) error("el apuntador salió del código");
    const Cuadruplo& q = prog_.cuadruplos[ip_ - 1];   /* 1. leer el cuádruplo */
    int siguiente = ip_ + 1;                          /* 2. avanzar el IP     */

    switch (q.op) {                                   /* 3. ejecutarlo        */
      case SUMA: case RESTA: case MULT: case DIV:
      case MAYOR: case MENOR: case DIFERENTE:
        operar(q);
        break;

      case ASIGNA:
        asignar(celda(q.res), celda(q.izq));
        break;

      case NEG: {
        const Valor& a = celda(q.izq);
        Valor& r = celda(q.res);
        if (std::holds_alternative<int>(r)) r = -entero(a);
        else r = -numero(a);
        break;
      }

      case PRINT:
        imprimir(celda(q.res));
        break;

      case READ:
        leer(celda(q.res));
        break;

      case GOTO:
        siguiente = q.res;
        break;

      case GOTOF: {
        const Valor& c = celda(q.izq);
        if (!std::holds_alternative<bool>(c)) error("GOTOF necesita un bool");
        if (!std::get<bool>(c)) siguiente = q.res;
        break;
      }

      case ERA: {   /* crea la memoria nueva con los recursos de la función */
        const Funcion& f = prog_.funciones.at(q.res);
        nuevas_.push({crear_memoria(f.variables, f.temporales), q.res});
        if (traza_)
          *traza_ << "[" << ip_ << "] ERA " << f.nombre << ": crea memoria nueva "
                  << texto(nuevas_.top().memoria) << '\n';
        break;
      }

      case PARAM: { /* argumento (memoria activa) -> parámetro k (memoria nueva) */
        MemoriaNueva& nueva = nuevas_.top();
        int dir_param = prog_.funciones.at(nueva.funcion).parametros.at(q.res - 1);
        asignar(celda(dir_param, nueva.memoria), celda(q.izq));
        if (traza_)
          *traza_ << "[" << ip_ << "] PARAM " << q.res << ": " << dir_param << " = "
                  << texto(nueva.memoria.at(dir_param)) << '\n';
        break;
      }

      case GOSUB: { /* duerme la memoria activa y despierta la nueva */
        if (static_cast<int>(dormidas_.size()) >= MAX_LLAMADAS)
          error("desbordamiento de la pila de ejecución (más de " +
                std::to_string(MAX_LLAMADAS) + " llamadas activas)");
        if (traza_)
          *traza_ << "[" << ip_ << "] GOSUB " << nombre(nuevas_.top().funcion) << ": duerme la memoria de "
                  << nombre(funcion_activa_) << " (regresa al " << ip_ + 1 << ") y despierta la de "
                  << nombre(nuevas_.top().funcion) << "; dormidas: " << dormidas_.size() + 1 << '\n';
        dormidas_.push({std::move(activa_), funcion_activa_, ip_ + 1});
        activa_ = std::move(nuevas_.top().memoria);
        funcion_activa_ = nuevas_.top().funcion;
        nuevas_.pop();
        siguiente = q.res;
        break;
      }

      case RETURN: { /* el valor (memoria activa) va a dir_retorno (global); luego sale */
        asignar(celda(q.res), celda(q.izq));
        if (traza_)
          *traza_ << "[" << ip_ << "] RETURN " << nombre(funcion_activa_) << ": " << q.res
                  << " = " << texto(celda(q.res)) << '\n';
        siguiente = salir_de_funcion("RETURN");
        break;
      }

      case ENDFUNC: /* libera la memoria activa y despierta la dormida */
        siguiente = salir_de_funcion("ENDFUNC");
        break;

      case END:
        if (traza_) *traza_ << "[" << ip_ << "] END: memoria global " << texto(global_) << '\n';
        return;

      default:
        error(std::string("código de operación ") + nombre_codigo(q.op) + " no se ejecuta");
    }
    ip_ = siguiente;                                  /* 4. repetir */
  }
}

} // namespace vm
