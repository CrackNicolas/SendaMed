// Reglas de validacion y fechas. No dependen de la pantalla.
// Las funciones Error_... devuelven "" si el dato es valido.
#ifndef VALIDATIONS_H
#define VALIDATIONS_H

#include <string>
#include "data/models.h"

std::string Minusculas(std::string s);
bool Iguales(const std::string &a, const std::string &b);  // sin distinguir mayusculas

std::string Error_nombre(const std::string &s);
std::string Error_texto(const std::string &s);
std::string Error_dni(const std::string &s);
std::string Error_numero(const std::string &s);
std::string Error_usuario(const std::string &s);
std::string Error_password(const std::string &s);

bool Fecha_valida(const Fecha &f);
bool Leer_fecha(const std::string &s, Fecha &f);  // formato DD/MM/AAAA
std::string Formato(const Fecha &f);
Fecha Hoy();
long Orden(const Fecha &f);       // para comparar fechas
int Dia_semana(const Fecha &f);   // 0 = lunes ... 6 = domingo
extern const char *const DIAS[7];

#endif
