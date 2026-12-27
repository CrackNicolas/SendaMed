// Interfaz de consola: menus y pantallas que se adaptan al tamano de la ventana
#ifndef UI_H
#define UI_H

#include <functional>
#include <string>
#include <vector>

enum Estilo { NORMAL, DESTACADO, EXITO, ERROR_, TENUE };

// Devuelve "" si el texto es valido, o el mensaje de error
typedef std::function<std::string(const std::string &)> Validador;

void Iniciar_consola();
void Restaurar_consola();

// Devuelve la opcion elegida, o -1 si se presiona Esc
int Menu(const std::string &titulo, const std::vector<std::string> &opciones, int inicial = 0,
         const std::string &subtitulo = "");

// Pantalla que acumula texto y preguntas. Las funciones bool devuelven false con Esc.
class Pantalla {
public:
	explicit Pantalla(const std::string &titulo);
	void Escribir(const std::string &texto, Estilo estilo = NORMAL);
	bool Pedir(const std::string &etiqueta, std::string &valor, size_t maximo,
	           const Validador &validar = Validador(), bool secreto = false);
	bool Confirmar(const std::string &pregunta, bool &respuesta);
	// Espera Enter o Esc. Con las flechas se puede desplazar el contenido.
	void Pausa();

private:
	struct Linea { std::string texto; Estilo estilo; };
	std::string titulo;
	std::vector<Linea> lineas;
	void Dibujar(const std::string &entrada, bool con_cursor, const std::string &ayuda, int &desplazamiento);
};

void Aviso(const std::string &titulo, const std::string &texto, Estilo estilo = NORMAL);

#endif
