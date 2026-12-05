#ifndef ARBOLAVL_H        // Evita que este archivo se lea más de una vez al compilar
#define ARBOLAVL_H        // Marca que este archivo ya fue leído


// ÁRBOL AVL hecho a mano: "LA LIBRETA DE CLIENTES"
// Es un árbol binario de búsqueda (ABB): a la izquierda de cada nodo van los apellidos que van antes
// en orden alfabético y a la derecha los que van después. Así, para buscar una familia se baja desde
// la raíz eligiendo izquierda o derecha, sin revisar a todas.
//
// Problema del ABB normal: si las familias llegan en orden (Aguilar, Arango, Cárdenas...), cada una
// queda a la derecha de la anterior y el árbol se vuelve una lista: buscar costaría O(n).
// Solución AVL: cada nodo guarda su ALTURA y, al insertar, se revisa el "factor de equilibrio"
//   factor = altura(izquierda) - altura(derecha)
// Si queda en 2 o en -2, el árbol se arregla con ROTACIONES (cambiar 3 punteros, O(1)):
//   izquierda-izquierda → rotación simple a la derecha
//   derecha-derecha     → rotación simple a la izquierda
//   izquierda-derecha   → rotación doble (izquierda en el hijo y luego derecha)
//   derecha-izquierda   → rotación doble (derecha en el hijo y luego izquierda)
// Así la altura nunca pasa de ~1,44·log2(n) y buscar e insertar cuestan O(log n).
//
// En el juego: la clave es el apellido de la familia ("Gómez") y el dato es su ficha
// (cuántas veces ha venido, cuántas comió, cuántas se fue molesta y cómo le fue la última vez).

#include <string>               // Para usar texto (std::string)
#include <cstddef>              // Para la constante NULL (puntero que no apunta a nada)
#include "ArregloDinamico.h"    // Para entregar recorridos (en orden y la forma del árbol)

const int VISITA_NINGUNA = 0;   // Familia nueva: nunca ha venido
const int VISITA_BUENA   = 1;   // La última vez comió y pagó
const int VISITA_MALA    = 2;   // La última vez se fue sin comer (de la fila o de la mesa)

class FichaCliente {            // Lo que la libreta recuerda de una familia
  public:
    FichaCliente() : apellido(""), visitas(0), buenas(0), malas(0), ultima(VISITA_NINGUNA), gastado(0) {}
    FichaCliente(std::string _apellido) : apellido(_apellido), visitas(0), buenas(0), malas(0), ultima(VISITA_NINGUNA), gastado(0) {}
  public:
    std::string apellido;       // CLAVE del árbol (orden alfabético)
    int visitas;                // Veces que ha llegado a la fila
    int buenas;                 // Veces que comió
    int malas;                  // Veces que se fue sin comer
    int ultima;                 // Cómo le fue la última vez (VISITA_NINGUNA, VISITA_BUENA o VISITA_MALA)
    int gastado;                // Dinero total de sus cuentas
};

class NodoAVL {                 // Un nodo del árbol: la ficha, su altura y sus dos hijos
  public:
    NodoAVL(const FichaCliente& _dato) : dato(_dato), altura(1), izq(NULL), der(NULL) {}
  public:
    FichaCliente dato;          // La ficha de la familia
    int altura;                 // Altura del subárbol que empieza aquí (una hoja tiene altura 1)
    NodoAVL* izq;               // Hijo izquierdo: apellidos que van antes
    NodoAVL* der;               // Hijo derecho: apellidos que van después
};

class NodoDibujo {              // Un nodo "aplanado" para que la página dibuje el árbol
  public:
    NodoDibujo() : altura(0), izq(-1), der(-1), nivel(0) {}
  public:
    FichaCliente dato;          // La ficha
    int altura;                 // Altura del nodo
    int izq, der;               // Posición de sus hijos en el mismo arreglo (-1 = no tiene)
    int nivel;                  // Profundidad (la raíz es 0)
};

class ArbolAVL {
  public:
    ArbolAVL() : raiz(NULL), cantidad(0), numRotaciones(0), ultimaRotacion("") {}
    ~ArbolAVL() { vaciar(); }                        // Al destruir el árbol se libera cada nodo

    void vaciar() {                                  // Borra todos los nodos: O(n)
      liberar(raiz);
      raiz = NULL;
      cantidad = 0;
      numRotaciones = 0;
      ultimaRotacion = "";
    }

    FichaCliente* buscar(const std::string& clave) {      // Baja desde la raíz: O(log n). NULL si no está
      NodoAVL* p = raiz;
      while (p != NULL) {
        if (clave == p->dato.apellido) return &(p->dato); // La encontró
        p = (clave < p->dato.apellido) ? p->izq : p->der; // Va antes → izquierda; va después → derecha
      }
      return NULL;
    }

    FichaCliente* insertar(const FichaCliente& ficha) {   // Agrega la familia y rebalancea: O(log n)
      FichaCliente* existe = buscar(ficha.apellido);
      if (existe != NULL) return existe;                  // Ya estaba: no se repite
      ultimaRotacion = "";
      raiz = insertarEn(raiz, ficha);                     // Inserta como en un ABB y arregla de abajo hacia arriba
      cantidad++;
      return buscar(ficha.apellido);                      // (las rotaciones movieron punteros, no las fichas)
    }

    int tamano() const { return cantidad; }               // Familias guardadas
    int alturaTotal() const { return altura(raiz); }      // Altura del árbol completo
    int rotaciones() const { return numRotaciones; }      // Rotaciones hechas desde que se vació
    std::string rotacionReciente() const { return ultimaRotacion; }   // Qué rotación hizo la última inserción ("" = ninguna)

    void enOrden(ArregloDinamico<FichaCliente>& salida) const {   // Recorrido en orden: queda alfabético. O(n)
      enOrdenDesde(raiz, salida);
    }

    void forma(ArregloDinamico<NodoDibujo>& salida) const {      // El árbol en preorden, con la posición de los hijos. O(n)
      formaDesde(raiz, 0, salida);
    }

    bool verificar() const {                              // Para las pruebas: ¿orden correcto, alturas correctas y factor entre -1 y 1?
      std::string anterior = "";
      bool primero = true;
      return verificarDesde(raiz, anterior, primero) >= 0;
    }

  private:
    static int altura(const NodoAVL* p) { return p == NULL ? 0 : p->altura; }
    static int mayor(int a, int b) { return a > b ? a : b; }
    static void actualizar(NodoAVL* p) { p->altura = 1 + mayor(altura(p->izq), altura(p->der)); }
    static int factor(const NodoAVL* p) { return altura(p->izq) - altura(p->der); }

    NodoAVL* rotarDerecha(NodoAVL* y) {                   // El hijo izquierdo sube y "y" baja a su derecha. O(1)
      NodoAVL* x = y->izq;
      y->izq = x->der;                                    // Lo que x tenía a la derecha pasa a ser hijo izquierdo de y
      x->der = y;
      actualizar(y);                                      // Primero y (quedó abajo), después x
      actualizar(x);
      numRotaciones++;
      return x;                                           // x es la nueva raíz de este subárbol
    }

    NodoAVL* rotarIzquierda(NodoAVL* x) {                 // El hijo derecho sube y "x" baja a su izquierda. O(1)
      NodoAVL* y = x->der;
      x->der = y->izq;
      y->izq = x;
      actualizar(x);
      actualizar(y);
      numRotaciones++;
      return y;
    }

    NodoAVL* insertarEn(NodoAVL* p, const FichaCliente& ficha) {
      if (p == NULL) return new NodoAVL(ficha);           // Llegó a un hueco: aquí va el nodo nuevo
      if (ficha.apellido < p->dato.apellido) p->izq = insertarEn(p->izq, ficha);
      else p->der = insertarEn(p->der, ficha);
      actualizar(p);                                      // De vuelta hacia la raíz: recalcula alturas...
      int f = factor(p);                                  // ...y revisa el equilibrio
      if (f > 1) {                                        // Cargado a la izquierda
        if (ficha.apellido < p->izq->dato.apellido) {     // Caso izquierda-izquierda
          anotarRotacion("simple a la derecha", p);
          return rotarDerecha(p);
        }
        anotarRotacion("doble izquierda-derecha", p);     // Caso izquierda-derecha
        p->izq = rotarIzquierda(p->izq);
        return rotarDerecha(p);
      }
      if (f < -1) {                                       // Cargado a la derecha
        if (ficha.apellido > p->der->dato.apellido) {     // Caso derecha-derecha
          anotarRotacion("simple a la izquierda", p);
          return rotarIzquierda(p);
        }
        anotarRotacion("doble derecha-izquierda", p);     // Caso derecha-izquierda
        p->der = rotarDerecha(p->der);
        return rotarIzquierda(p);
      }
      return p;                                           // Equilibrado: no hay que rotar
    }

    void anotarRotacion(const std::string& tipo, const NodoAVL* p) {   // Guarda la primera rotación de esta inserción (para la página)
      if (ultimaRotacion.empty()) ultimaRotacion = "Rotación " + tipo + " en " + p->dato.apellido;
    }

    static void liberar(NodoAVL* p) {                     // Libera los hijos y después el nodo (postorden)
      if (p == NULL) return;
      liberar(p->izq);
      liberar(p->der);
      delete p;
    }

    static void enOrdenDesde(const NodoAVL* p, ArregloDinamico<FichaCliente>& salida) {
      if (p == NULL) return;
      enOrdenDesde(p->izq, salida);                       // Primero los que van antes...
      salida.agregar(p->dato);                            // ...luego este...
      enOrdenDesde(p->der, salida);                       // ...y después los que van después
    }

    static int formaDesde(const NodoAVL* p, int nivel, ArregloDinamico<NodoDibujo>& salida) {
      if (p == NULL) return -1;
      int yo = salida.tamano();                           // Preorden: el nodo antes que sus hijos
      NodoDibujo d;
      d.dato = p->dato;
      d.altura = p->altura;
      d.nivel = nivel;
      salida.agregar(d);
      int i = formaDesde(p->izq, nivel + 1, salida);
      int k = formaDesde(p->der, nivel + 1, salida);
      salida[yo].izq = i;
      salida[yo].der = k;
      return yo;
    }

    static int verificarDesde(const NodoAVL* p, std::string& anterior, bool& primero) {   // Devuelve la altura, o -1 si algo está mal
      if (p == NULL) return 0;
      int hi = verificarDesde(p->izq, anterior, primero);
      if (hi < 0) return -1;
      if (!primero && !(anterior < p->dato.apellido)) return -1;   // En orden debe quedar estrictamente alfabético
      anterior = p->dato.apellido;
      primero = false;
      int hd = verificarDesde(p->der, anterior, primero);
      if (hd < 0) return -1;
      if (hi - hd > 1 || hd - hi > 1) return -1;          // Factor de equilibrio fuera de -1..1
      if (p->altura != 1 + mayor(hi, hd)) return -1;      // Altura guardada incorrecta
      return p->altura;
    }

    ArbolAVL(const ArbolAVL&);                            // No se copia (tiene punteros propios)
    ArbolAVL& operator=(const ArbolAVL&);

    NodoAVL* raiz;                // Raíz del árbol (NULL = vacío)
    int cantidad;                 // Nodos guardados
    int numRotaciones;            // Rotaciones hechas (para mostrarlo en la página)
    std::string ultimaRotacion;   // Texto de la rotación de la última inserción
};

#endif                    // Fin de la protección contra lecturas repetidas
