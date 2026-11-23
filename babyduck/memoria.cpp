/* ============================================================
 * memoria.cpp — Memoria virtual de Baby_Duck
 * ============================================================ */

#include "memoria.hpp"

#include <stdexcept>

namespace semantica {

namespace {

int idx(Segmento s) { return static_cast<int>(s); }
int idx(TipoDir t) { return static_cast<int>(t); }

/* Base de cada rango; -1 = ese segmento no tiene ese tipo. */
constexpr int BASES[4][4] = {
  /*              int    float  bool   string */
  /* Global    */ { 1000,  2000,    -1,    -1 },
  /* Local     */ { 3000,  4000,    -1,    -1 },
  /* Temporal  */ { 5000,  6000,  7000,    -1 },
  /* Constante */ { 8000,  9000,    -1, 10000 },
};

/* Rellena con espacios contando caracteres, no bytes. */
std::string col(const std::string& s, std::size_t ancho)
{
  std::size_t n = 0;
  for (unsigned char c : s)
    if ((c & 0xC0) != 0x80) ++n;
  return s + std::string(n < ancho ? ancho - n : 1, ' ');
}

} // namespace

MemoriaVirtual::MemoriaVirtual()
{
  for (int s = 0; s < 4; ++s)
    for (int t = 0; t < 4; ++t)
      siguiente_[s][t] = BASES[s][t];
}

int MemoriaVirtual::base(Segmento s, TipoDir t) { return BASES[idx(s)][idx(t)]; }

int MemoriaVirtual::asignar(Segmento s, TipoDir t)
{
  int b = base(s, t);
  if (b < 0)
    throw std::out_of_range("no hay memoria " + nombre(s) + " de tipo " + nombre(t));
  int& sig = siguiente_[idx(s)][idx(t)];
  if (sig >= b + TAMANO)
    throw std::out_of_range("se acabó la memoria " + nombre(s) + " de tipo " + nombre(t) +
                            " (" + std::to_string(TAMANO) + " direcciones)");
  return sig++;
}

int MemoriaVirtual::constante(const std::string& valor, TipoDir t)
{
  auto llave = std::make_pair(t, valor);
  auto it = dir_cte_.find(llave);
  if (it != dir_cte_.end()) return it->second;
  int d = asignar(Segmento::Constante, t);
  dir_cte_.emplace(llave, d);
  constantes_.push_back({d, t, valor});
  return d;
}

void MemoriaVirtual::reiniciar_locales()
{
  for (int t = 0; t < 4; ++t) {
    siguiente_[idx(Segmento::Local)][t] = BASES[idx(Segmento::Local)][t];
    siguiente_[idx(Segmento::Temporal)][t] = BASES[idx(Segmento::Temporal)][t];
  }
}

Recursos MemoriaVirtual::usados(Segmento s) const
{
  auto cuenta = [&](TipoDir t) {
    int b = base(s, t);
    return b < 0 ? 0 : siguiente_[idx(s)][idx(t)] - b;
  };
  return {cuenta(TipoDir::Int), cuenta(TipoDir::Float), cuenta(TipoDir::Bool)};
}

std::string MemoriaVirtual::nombre(Segmento s)
{
  switch (s) {
    case Segmento::Global:    return "global";
    case Segmento::Local:     return "local";
    case Segmento::Temporal:  return "temporal";
    case Segmento::Constante: return "constante";
  }
  return "?";
}

std::string MemoriaVirtual::nombre(TipoDir t)
{
  switch (t) {
    case TipoDir::Int:    return "int";
    case TipoDir::Float:  return "float";
    case TipoDir::Bool:   return "bool";
    case TipoDir::String: return "string";
  }
  return "?";
}

void MemoriaVirtual::imprimir_distribucion(std::ostream& os)
{
  os << "== Distribución de memoria virtual ==\n"
     << col("segmento", 12) << col("int", 13) << col("float", 13) << col("bool", 13) << "string\n";
  const Segmento segs[] = {Segmento::Global, Segmento::Local, Segmento::Temporal, Segmento::Constante};
  const TipoDir tipos[] = {TipoDir::Int, TipoDir::Float, TipoDir::Bool, TipoDir::String};
  for (Segmento s : segs) {
    os << col(nombre(s), 12);
    for (TipoDir t : tipos) {
      int b = base(s, t);
      std::string r = b < 0 ? "—" : std::to_string(b) + "-" + std::to_string(b + TAMANO - 1);
      os << (t == TipoDir::String ? r : col(r, 13));
    }
    os << '\n';
  }
}

void MemoriaVirtual::imprimir_constantes(std::ostream& os) const
{
  os << "== Tabla de constantes ==\n" << col("dirección", 11) << col("tipo", 8) << "valor\n";
  for (const Constante& c : constantes_)
    os << col(std::to_string(c.dir), 11) << col(nombre(c.tipo), 8) << c.valor << '\n';
  if (constantes_.empty()) os << "(vacía)\n";
}

} // namespace semantica
