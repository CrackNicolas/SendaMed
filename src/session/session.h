// Inicio y cierre de sesion. Medicos y recepcion tienen sesiones separadas.
#ifndef SESSION_H
#define SESSION_H

#include <string>

struct Sesion {
	bool activa;
	std::string nombre;
	std::string clave;  // matricula del medico o usuario de recepcion
	Sesion() : activa(false) {}
};

void Iniciar_sesion_medico(Sesion &sesion);
void Iniciar_sesion_recepcion(Sesion &sesion);

#endif
