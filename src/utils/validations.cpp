#include "utils/validations.h"
#include <cstdio>
#include <ctime>

using std::string;

const char *const DIAS[7] = {"Lunes", "Martes", "Miercoles", "Jueves", "Viernes", "Sabado", "Domingo"};

namespace {
bool Mayuscula(unsigned char c) { return c >= 'A' && c <= 'Z'; }
bool Minuscula(unsigned char c) { return c >= 'a' && c <= 'z'; }
bool Digito(unsigned char c) { return c >= '0' && c <= '9'; }
bool Solo_digitos(const string &s) {
	for (size_t i = 0; i < s.size(); i++)
		if (!Digito(s[i])) return false;
	return !s.empty();
}
}

string Minusculas(string s) {
	for (size_t i = 0; i < s.size(); i++)
		if (Mayuscula(s[i])) s[i] += 'a' - 'A';
	return s;
}
bool Iguales(const string &a, const string &b) { return Minusculas(a) == Minusculas(b); }

string Error_nombre(const string &s) {
	if (s.size() < 3) return "Debe tener al menos 3 letras.";
	for (size_t i = 0; i < s.size(); i++) {
		unsigned char c = s[i];
		if (!Mayuscula(c) && !Minuscula(c) && c != ' ' && c < 128) return "Ingrese solo letras y espacios.";
	}
	return "";
}
string Error_texto(const string &s) { return s.size() < 3 ? "Debe tener al menos 3 caracteres." : ""; }
string Error_dni(const string &s) {
	return Solo_digitos(s) && s.size() >= 6 && s.size() <= 10 ? "" : "Ingrese entre 6 y 10 numeros, sin puntos.";
}
string Error_numero(const string &s) { return Solo_digitos(s) ? "" : "Ingrese solo numeros."; }

string Error_usuario(const string &s) {
	if (s.size() < 6 || s.size() > 9) return "Debe tener entre 6 y 9 caracteres.";
	if (!Minuscula(s[0])) return "Debe comenzar con una letra minuscula.";
	int mayusculas = 0, numeros = 0;
	for (size_t i = 0; i < s.size(); i++) {
		if (Mayuscula(s[i])) mayusculas++;
		else if (Digito(s[i])) numeros++;
		else if (!Minuscula(s[i]) && string("+-/*?").find(s[i]) == string::npos)
			return "Solo letras, numeros y los simbolos + - / * ?";
	}
	if (mayusculas < 2) return "Debe tener al menos 2 letras mayusculas.";
	if (numeros > 3) return "Puede tener como maximo 3 numeros.";
	return "";
}
string Error_password(const string &s) {
	bool may = false, min = false, num = false;
	for (size_t i = 0; i < s.size(); i++) {
		if (Mayuscula(s[i])) may = true;
		else if (Minuscula(s[i])) min = true;
		else if (Digito(s[i])) num = true;
		else return "Solo letras y numeros, sin espacios ni acentos.";
	}
	if (s.size() < 6) return "Debe tener al menos 6 caracteres.";
	if (!may || !min || !num) return "Necesita una mayuscula, una minuscula y un numero.";
	string m = Minusculas(s);
	for (size_t i = 0; i + 1 < m.size(); i++) {
		if (Minuscula(m[i]) && m[i + 1] == m[i] + 1) return "No use letras consecutivas (como ab o xy).";
		if (i + 2 < m.size() && Digito(m[i]) && m[i + 1] == m[i] + 1 && m[i + 2] == m[i] + 2)
			return "No use numeros consecutivos (como 123).";
	}
	return "";
}

bool Fecha_valida(const Fecha &f) {
	if (f.AAAA < 1900 || f.AAAA > 2100 || f.MM < 1 || f.MM > 12 || f.DD < 1) return false;
	int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if ((f.AAAA % 4 == 0 && f.AAAA % 100 != 0) || f.AAAA % 400 == 0) dias[1] = 29;
	return f.DD <= dias[f.MM - 1];
}
bool Leer_fecha(const string &s, Fecha &f) {
	Fecha t;
	char sobra;
	if (sscanf(s.c_str(), "%d/%d/%d%c", &t.DD, &t.MM, &t.AAAA, &sobra) != 3 || !Fecha_valida(t)) return false;
	f = t;
	return true;
}
string Formato(const Fecha &f) {
	char texto[40];
	snprintf(texto, sizeof(texto), "%02d/%02d/%04d", f.DD, f.MM, f.AAAA);
	return texto;
}
Fecha Hoy() {
	time_t ahora = time(0);
	tm *t = localtime(&ahora);
	Fecha f = {t->tm_mday, t->tm_mon + 1, t->tm_year + 1900};
	return f;
}
long Orden(const Fecha &f) { return f.AAAA * 10000L + f.MM * 100 + f.DD; }
int Dia_semana(const Fecha &f) {
	static const int t[12] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
	int a = f.AAAA - (f.MM < 3);
	int domingo_cero = (a + a / 4 - a / 100 + a / 400 + t[f.MM - 1] + f.DD) % 7;
	return (domingo_cero + 6) % 7;
}
