/* ============================================================
 * memoria.hpp — Memoria virtual de Baby_Duck
 *
 * Reparte las direcciones virtuales por segmento y tipo:
 *
 *   Segmento     int          float        bool         string
 *   Global       1000–1999    2000–2999    —            —
 *   Local        3000–3999    4000–4999    —            —
 *   Temporal     5000–5999    6000–6999    7000–7999    —
 *   Constante    8000–8999    9000–9999    —            10000–10999
 *
 * Locales y temporales se reinician al empezar cada función (y main):
 * cada llamada tiene su propia memoria local, así que las direcciones
 * se repiten entre funciones. Las constantes se guardan una sola vez.
 * empieza en 1000 para dejar espacio a las direcciones de error (0–999)
 * y a las de recursos (ERA).
 *
 * No depende de semantica.hpp
 * ============================================================ */

#pragma once

#include <map>
#include <ostream>
#include <string>
#include <utility>
#include <vector>

namespace semantica {

enum class Segmento { Global, Local, Temporal, Constante };
enum class TipoDir { Int, Float, Bool, String };

/* Primero cuantas direcciones de cada tipo usa un segmento (lo que pide el ERA como recurso). */
struct Recursos {
  int ints = 0;
  int floats = 0;
  int bools = 0;
};

struct Constante {
  int dir;
  TipoDir tipo;
  std::string valor;
};

class MemoriaVirtual {
public:
  static constexpr int TAMANO = 1000;   /* direcciones por segmento y tipo */

  MemoriaVirtual();

  /* Siguiente dirección libre. std::out_of_range si se acaba el rango
     o si el segmento no tiene ese tipo(-1) */
  int asignar(Segmento s, TipoDir t);

  /* Dirección de una constante; si ya existía, regresa la misma. */
  int constante(const std::string& valor, TipoDir t);

  /* Al empezar una función o main: locales y temporales desde su base. */
  void reiniciar_locales();

  Recursos usados(Segmento s) const;
  const std::vector<Constante>& constantes() const { return constantes_; }

  static int base(Segmento s, TipoDir t);   /* -1 si el segmento no tiene ese tipo */
  static std::string nombre(Segmento s);
  static std::string nombre(TipoDir t);
  static void imprimir_distribucion(std::ostream& os);
  void imprimir_constantes(std::ostream& os) const;

private:
  int siguiente_[4][4];  /* [segmento][tipo] */
  std::map<std::pair<TipoDir, std::string>, int> dir_cte_;
  std::vector<Constante> constantes_;
};

} // namespace semantica
