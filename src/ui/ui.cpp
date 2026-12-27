#include "ui/ui.h"
#include <conio.h>
#include <windows.h>

using std::string;
using std::vector;

namespace {

const WORD BLANCO = 15, GRIS = 7, OSCURO = 8, CIAN = 11, VERDE = 10, ROJO = 12, SELECCION = 0xB0;
enum { ARRIBA = 1000, ABAJO, RE_PAG, AV_PAG, CAMBIO_TAMANO };

HANDLE salida;
WORD color_original = GRIS;
UINT pagina_salida, pagina_entrada;

struct Tamano { int ancho, alto; };
struct Fila { string texto; WORD color; int desde, largo; };  // desde/largo: tramo resaltado

SMALL_RECT Ventana() {
	CONSOLE_SCREEN_BUFFER_INFO info;
	SMALL_RECT r = {0, 0, 79, 24};
	if (GetConsoleScreenBufferInfo(salida, &info)) r = info.srWindow;
	return r;
}
Tamano Medir() {
	SMALL_RECT r = Ventana();
	Tamano t = {r.Right - r.Left + 1, r.Bottom - r.Top + 1};
	return t;
}
int Ancho_panel() {
	int ancho = Medir().ancho - 4;
	if (ancho > 78) ancho = 78;
	return ancho < 20 ? 20 : ancho;
}
void Mostrar_cursor(bool visible) {
	CONSOLE_CURSOR_INFO c = {20, visible};
	SetConsoleCursorInfo(salida, &c);
}
// Parte un texto en lineas sin cortar palabras
vector<string> Partir(const string &texto, int ancho) {
	vector<string> lineas;
	size_t ini = 0;
	do {
		size_t fin = texto.size();
		if (fin - ini > (size_t)ancho) {
			fin = texto.rfind(' ', ini + ancho);
			if (fin == string::npos || fin <= ini) fin = ini + ancho;
		}
		lineas.push_back(texto.substr(ini, fin - ini));
		ini = fin;
		while (ini < texto.size() && texto[ini] == ' ') ini++;
	} while (ini < texto.size());
	return lineas;
}
string Centrar(const string &texto, int ancho) {
	int sobra = ancho - (int)texto.size();
	if (sobra < 0) return texto.substr(0, ancho);
	return string(sobra / 2, ' ') + texto + string(sobra - sobra / 2, ' ');
}
// Escribe una fila completa de la ventana, sin parpadeo
void Pintar_fila(int fila, const Fila &f) {
	SMALL_RECT v = Ventana();
	Tamano t = Medir();
	int panel = Ancho_panel();
	int margen = t.ancho > panel ? (t.ancho - panel) / 2 : 0;
	string linea(t.ancho, ' ');
	vector<WORD> colores(t.ancho, GRIS);
	for (size_t i = 0; i < f.texto.size() && margen + (int)i < t.ancho; i++) {
		linea[margen + i] = f.texto[i];
		colores[margen + i] = ((int)i >= f.desde && (int)i < f.desde + f.largo) ? SELECCION : f.color;
	}
	COORD pos = {v.Left, (SHORT)(v.Top + fila)};
	DWORD escritos;
	WriteConsoleOutputCharacterA(salida, linea.c_str(), (DWORD)linea.size(), pos, &escritos);
	WriteConsoleOutputAttribute(salida, &colores[0], (DWORD)colores.size(), pos, &escritos);
}
Fila Nueva(const string &texto, WORD color) {
	Fila f = {texto, color, 0, 0};
	return f;
}
Fila Borde(int izq, int der) {
	return Nueva(string(1, (char)izq) + string(Ancho_panel() - 2, (char)205) + string(1, (char)der), CIAN);
}
vector<Fila> Encabezado(const string &titulo, const string &subtitulo) {
	int interior = Ancho_panel() - 2;
	vector<Fila> filas;
	filas.push_back(Borde(201, 187));
	vector<string> t = Partir(titulo, interior - 2);
	for (size_t i = 0; i < t.size(); i++)
		filas.push_back(Nueva(string(1, (char)186) + Centrar(t[i], interior) + string(1, (char)186), BLANCO));
	if (!subtitulo.empty())
		filas.push_back(Nueva(string(1, (char)186) + Centrar(subtitulo, interior) + string(1, (char)186), OSCURO));
	filas.push_back(Borde(200, 188));
	filas.push_back(Nueva("", GRIS));
	return filas;
}
// Dibuja encabezado, la parte visible del cuerpo y la ayuda al pie
void Componer(const vector<Fila> &cabeza, const vector<Fila> &cuerpo, int primera, const string &ayuda) {
	Tamano t = Medir();
	vector<string> pie = Partir(ayuda, Ancho_panel());
	int disponible = t.alto - (int)cabeza.size() - (int)pie.size() - 1;
	int fila = 0;
	for (size_t i = 0; i < cabeza.size() && fila < t.alto; i++) Pintar_fila(fila++, cabeza[i]);
	for (int i = 0; i < disponible && fila < t.alto; i++) {
		size_t k = primera + i;
		Pintar_fila(fila++, k < cuerpo.size() ? cuerpo[k] : Nueva("", GRIS));
	}
	while (fila < t.alto - (int)pie.size()) Pintar_fila(fila++, Nueva("", GRIS));
	for (size_t i = 0; i < pie.size() && fila < t.alto; i++)
		Pintar_fila(fila++, Nueva(Centrar(pie[i], Ancho_panel()), OSCURO));
}
int Filas_de_cuerpo(const vector<Fila> &cabeza, const string &ayuda) {
	int n = Medir().alto - (int)cabeza.size() - (int)Partir(ayuda, Ancho_panel()).size() - 1;
	return n < 1 ? 1 : n;
}
void Limpiar() {
	CONSOLE_SCREEN_BUFFER_INFO info;
	if (!GetConsoleScreenBufferInfo(salida, &info)) return;
	COORD cero = {0, 0};
	DWORD escritos, celdas = info.dwSize.X * info.dwSize.Y;
	FillConsoleOutputCharacterA(salida, ' ', celdas, cero, &escritos);
	FillConsoleOutputAttribute(salida, GRIS, celdas, cero, &escritos);
	SetConsoleCursorPosition(salida, cero);
}
// Espera una tecla. Si cambia el tamano de la ventana avisa para volver a dibujar.
int Leer_tecla() {
	Tamano antes = Medir();
	while (!_kbhit()) {
		Sleep(30);
		Tamano ahora = Medir();
		if (ahora.ancho != antes.ancho || ahora.alto != antes.alto) {
			Sleep(120);
			Limpiar();
			return CAMBIO_TAMANO;
		}
	}
	int c = _getch();
	if (c != 0 && c != 224) return c;
	switch (_getch()) {
		case 72: return ARRIBA;
		case 80: return ABAJO;
		case 73: return RE_PAG;
		case 81: return AV_PAG;
	}
	return -1;
}
bool Es_imprimible(int c) {
	if (c >= 32 && c <= 126) return true;
	return c >= 128 && c <= 254;  // acentos y enie
}

}  // namespace

void Iniciar_consola() {
	salida = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO info;
	if (GetConsoleScreenBufferInfo(salida, &info)) color_original = info.wAttributes;
	pagina_salida = GetConsoleOutputCP();
	pagina_entrada = GetConsoleCP();
	SetConsoleOutputCP(850);
	SetConsoleCP(850);
	SetConsoleTitleA("Sistema Hospitalario");
	Limpiar();
}
void Restaurar_consola() {
	SetConsoleTextAttribute(salida, color_original);
	Limpiar();
	Mostrar_cursor(true);
	SetConsoleOutputCP(pagina_salida);
	SetConsoleCP(pagina_entrada);
}

int Menu(const string &titulo, const vector<string> &opciones, int inicial, const string &subtitulo) {
	int elegida = inicial, n = (int)opciones.size();
	const string ayuda = "Flechas: moverse   Enter: elegir   Esc: volver";
	Limpiar();
	Mostrar_cursor(false);
	for (;;) {
		vector<Fila> cabeza = Encabezado(titulo, subtitulo), cuerpo;
		int panel = Ancho_panel(), alto = Filas_de_cuerpo(cabeza, ayuda);
		bool espaciado = n * 2 <= alto;
		int inicio = 0, fin = 0;
		for (int i = 0; i < n; i++) {
			vector<string> partes = Partir(opciones[i], panel - 10);
			if (i == elegida) inicio = (int)cuerpo.size();
			for (size_t k = 0; k < partes.size(); k++) {
				string texto = (k == 0 && i == elegida ? "  > " : "    ") + partes[k];
				texto.resize(panel - 4, ' ');
				Fila f = {"  " + texto, GRIS, 2, i == elegida ? panel - 4 : 0};
				cuerpo.push_back(f);
			}
			if (i == elegida) fin = (int)cuerpo.size();
			if (espaciado) cuerpo.push_back(Nueva("", GRIS));
		}
		int primera = fin > alto ? fin - alto : 0;
		if (primera > inicio) primera = inicio;
		Componer(cabeza, cuerpo, primera, ayuda);
		int t = Leer_tecla();
		if (t == ARRIBA) elegida = (elegida + n - 1) % n;
		else if (t == ABAJO) elegida = (elegida + 1) % n;
		else if (t == 13) return elegida;
		else if (t == 27) return -1;
	}
}

Pantalla::Pantalla(const string &t) : titulo(t) {
	Limpiar();
}
void Pantalla::Escribir(const string &texto, Estilo estilo) {
	Linea l = {texto, estilo};
	lineas.push_back(l);
}
void Pantalla::Dibujar(const string &entrada, bool con_cursor, const string &ayuda, int &desplazamiento) {
	static const WORD colores[] = {GRIS, CIAN, VERDE, ROJO, OSCURO};
	vector<Fila> cabeza = Encabezado(titulo, ""), cuerpo;
	int ancho = Ancho_panel() - 2;
	for (size_t i = 0; i < lineas.size(); i++) {
		vector<string> partes = Partir(lineas[i].texto, ancho);
		for (size_t k = 0; k < partes.size(); k++) cuerpo.push_back(Nueva(" " + partes[k], colores[lineas[i].estilo]));
	}
	if (con_cursor) {
		// La entrada se muestra en su propia linea y se corta a lo ancho
		for (size_t ini = 0;; ini += ancho - 2) {
			cuerpo.push_back(Nueva(" > " + entrada.substr(ini, ancho - 2), BLANCO));
			if (entrada.size() < ini + ancho - 2) break;
		}
	}
	int alto = Filas_de_cuerpo(cabeza, ayuda);
	int maximo = (int)cuerpo.size() > alto ? (int)cuerpo.size() - alto : 0;
	if (desplazamiento < 0 || desplazamiento > maximo) desplazamiento = maximo;
	Componer(cabeza, cuerpo, desplazamiento, ayuda);
	Mostrar_cursor(con_cursor);
	if (con_cursor) {
		SMALL_RECT v = Ventana();
		int margen = (Medir().ancho - Ancho_panel()) / 2;
		if (margen < 0) margen = 0;
		COORD pos = {(SHORT)(v.Left + margen + cuerpo.back().texto.size()),
		             (SHORT)(v.Top + cabeza.size() + cuerpo.size() - 1 - desplazamiento)};
		SetConsoleCursorPosition(salida, pos);
	}
}
bool Pantalla::Pedir(const string &etiqueta, string &valor, size_t maximo, const Validador &validar, bool secreto) {
	Escribir(etiqueta, DESTACADO);
	string entrada, error;
	for (;;) {
		int abajo = -1;
		if (!error.empty()) Escribir(error, ERROR_);
		Dibujar(secreto ? string(entrada.size(), '*') : entrada, true, "Enter: aceptar   Esc: cancelar", abajo);
		if (!error.empty()) lineas.pop_back();
		int t = Leer_tecla();
		if (t == 27) return false;
		if (t == 8) {
			if (!entrada.empty()) entrada.erase(entrada.size() - 1);
		} else if (t == 13) {
			while (!entrada.empty() && entrada[entrada.size() - 1] == ' ') entrada.erase(entrada.size() - 1);
			while (!entrada.empty() && entrada[0] == ' ') entrada.erase(0, 1);
			error = validar ? validar(entrada) : "";
			if (!error.empty() && secreto) entrada.clear();
			if (error.empty()) {
				Escribir("> " + (secreto ? string(entrada.size(), '*') : entrada));
				valor = entrada;
				return true;
			}
		} else if (t < 256 && Es_imprimible(t) && entrada.size() < maximo) {
			entrada += (char)t;
			error.clear();
		}
	}
}
bool Pantalla::Confirmar(const string &pregunta, bool &respuesta) {
	string r;
	bool ok = Pedir(pregunta + " (S/N)", r, 1, [](const string &s) -> string {
		return (s == "s" || s == "S" || s == "n" || s == "N") ? "" : "Responda con S o N.";
	});
	if (ok) respuesta = (r == "s" || r == "S");
	return ok;
}
void Pantalla::Pausa() {
	int desplazamiento = -1;
	for (;;) {
		Dibujar("", false, "Enter: continuar   Flechas: desplazar", desplazamiento);
		int t = Leer_tecla();
		if (t == 13 || t == 27) return;
		if (t == ARRIBA && desplazamiento > 0) desplazamiento--;
		if (t == ABAJO) desplazamiento++;
		if (t == RE_PAG) desplazamiento = desplazamiento > 10 ? desplazamiento - 10 : 0;
		if (t == AV_PAG) desplazamiento += 10;
		if (t == CAMBIO_TAMANO) desplazamiento = -1;
	}
}
void Aviso(const string &titulo, const string &texto, Estilo estilo) {
	Pantalla p(titulo);
	p.Escribir(texto, estilo);
	p.Pausa();
}
