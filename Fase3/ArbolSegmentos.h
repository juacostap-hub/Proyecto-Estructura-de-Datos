#ifndef ARBOLSEGMENTOS_H  // Evita que este archivo se lea más de una vez al compilar
#define ARBOLSEGMENTOS_H  // Marca que este archivo ya fue leído


// ÁRBOL DE SEGMENTOS hecho a mano: "EL RELOJ DEL DÍA"
// Sirve para preguntar cosas de un TRAMO de ticks muy rápido, por ejemplo:
//   "¿cuántas mesas serviste entre el tick 41 y el 60?"  o  "¿cuánto cobraste entre el 61 y el 80?"
// Cada hoja es un tick del día. Cada nodo de arriba guarda la SUMA y el MÁXIMO de las hojas que tiene debajo:
/*
                      [1..8]
                 /             \
            [1..4]             [5..8]
           /      \           /      \
       [1..2]   [3..4]    [5..6]   [7..8]
       /   \    /   \     /   \    /   \
      1     2  3     4   5     6  7     8        ← hojas = ticks

*/
// - Actualizar un tick: se cambia su hoja y se arreglan solo sus antepasados → O(log n).
// - Consultar un tramo [a..b]: se juntan pocos nodos que lo cubren completo → O(log n).
//   (Sumar tick por tick sería O(n): con 150 ticks y una consulta en cada tick, la diferencia se nota.)
// El árbol se guarda en un arreglo, como el montículo: el nodo k tiene a sus hijos en 2k y 2k+1.
// Se reserva 4·n casillas, que siempre alcanzan para un árbol de n hojas.

#include <cstddef>        // Para la constante NULL (puntero que no apunta a nada)

class ArbolSegmentos {
  public:
    ArbolSegmentos() : n(0), suma(NULL), maximo(NULL) {}
    ~ArbolSegmentos() { liberar(); }

    void construir(int hojas) {                      // Árbol con "hojas" posiciones (1..hojas), todas en 0: O(n)
      liberar();
      n = hojas;
      suma = new int[4 * n];                         // Arreglos hechos a mano (sin vector)
      maximo = new int[4 * n];
      for (int i = 0; i < 4 * n; i++) { suma[i] = 0; maximo[i] = 0; }
    }

    void sumarEn(int pos, int cantidad) {            // La hoja "pos" aumenta en "cantidad": O(log n)
      if (n == 0 || pos < 1 || pos > n) return;
      sumarDesde(1, 1, n, pos, cantidad);
    }

    int consultarSuma(int a, int b) const {          // Suma de las hojas a..b: O(log n)
      if (n == 0) return 0;
      if (a < 1) a = 1;
      if (b > n) b = n;
      if (a > b) return 0;
      return sumaDesde(1, 1, n, a, b);
    }

    int consultarMaximo(int a, int b) const {        // Hoja más alta entre a y b: O(log n)
      if (n == 0) return 0;
      if (a < 1) a = 1;
      if (b > n) b = n;
      if (a > b) return 0;
      return maximoDesde(1, 1, n, a, b);
    }

    int hojas() const { return n; }                  // Cuántos ticks cubre
    int nodosUsados() const { return n == 0 ? 0 : 2 * n - 1; }   // Nodos reales del árbol (para la página)

  private:
    void sumarDesde(int k, int ini, int fin, int pos, int cantidad) {
      if (ini == fin) {                              // Llegó a la hoja
        suma[k] += cantidad;
        maximo[k] = suma[k];
        return;
      }
      int medio = (ini + fin) / 2;
      if (pos <= medio) sumarDesde(2 * k, ini, medio, pos, cantidad);   // La hoja está en la mitad izquierda...
      else sumarDesde(2 * k + 1, medio + 1, fin, pos, cantidad);        // ...o en la derecha
      suma[k] = suma[2 * k] + suma[2 * k + 1];                          // De vuelta: se arreglan los antepasados
      maximo[k] = maximo[2 * k] > maximo[2 * k + 1] ? maximo[2 * k] : maximo[2 * k + 1];
    }

    int sumaDesde(int k, int ini, int fin, int a, int b) const {
      if (a <= ini && fin <= b) return suma[k];      // El nodo queda completo dentro del tramo: se usa entero
      int medio = (ini + fin) / 2, total = 0;
      if (a <= medio) total += sumaDesde(2 * k, ini, medio, a, b);
      if (b > medio) total += sumaDesde(2 * k + 1, medio + 1, fin, a, b);
      return total;
    }

    int maximoDesde(int k, int ini, int fin, int a, int b) const {
      if (a <= ini && fin <= b) return maximo[k];
      int medio = (ini + fin) / 2, m = 0;
      bool hay = false;
      if (a <= medio) { m = maximoDesde(2 * k, ini, medio, a, b); hay = true; }
      if (b > medio) {
        int d = maximoDesde(2 * k + 1, medio + 1, fin, a, b);
        if (!hay || d > m) m = d;
      }
      return m;
    }

    void liberar() {
      delete[] suma;
      delete[] maximo;
      suma = NULL;
      maximo = NULL;
      n = 0;
    }

    ArbolSegmentos(const ArbolSegmentos&);          // No se copia (tiene arreglos propios)
    ArbolSegmentos& operator=(const ArbolSegmentos&);

    int n;                // Cantidad de hojas
    int* suma;            // suma[k]: suma de las hojas que cubre el nodo k
    int* maximo;          // maximo[k]: hoja más alta que cubre el nodo k
};

#endif                    // Fin de la protección contra lecturas repetidas
