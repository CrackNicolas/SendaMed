#include "session/session.h"
#include "data/storage.h"
#include "ui/ui.h"
#include "utils/validations.h"

using std::string;
using std::vector;

void Iniciar_sesion_medico(Sesion &sesion) {
	Pantalla p("INICIAR SESION - CONSULTORIO");
	vector<Medico> medicos = Leer<Medico>(ARCHIVO_MEDICOS);
	if (medicos.empty()) {
		p.Escribir("Todavia no hay medicos. Registre uno en Administracion.", ERROR_);
		p.Pausa();
		return;
	}
	string nombre, password, matricula;
	if (!p.Pedir("Nombre y apellido", nombre, 79, Error_nombre)) return;
	if (!p.Pedir("Password", password, 14, Validador(), true)) return;
	if (!p.Pedir("Matricula", matricula, 19, Error_numero)) return;
	for (size_t i = 0; i < medicos.size(); i++) {
		const Medico &m = medicos[i];
		if (Iguales(Texto(m.apellido_nombre), nombre) && Texto(m.password) == password && Texto(m.matricula) == matricula) {
			sesion.activa = true;
			sesion.nombre = Texto(m.apellido_nombre);
			sesion.clave = matricula;
			p.Escribir("Inicio de sesion correcto.", EXITO);
			p.Pausa();
			return;
		}
	}
	p.Escribir("Los datos no coinciden. Vuelva a intentar.", ERROR_);
	p.Pausa();
}

void Iniciar_sesion_recepcion(Sesion &sesion) {
	Pantalla p("INICIAR SESION - RECEPCION");
	vector<Usuario> usuarios = Leer<Usuario>(ARCHIVO_USUARIOS);
	if (usuarios.empty()) {
		p.Escribir("Todavia no hay usuarios. Registre uno en Administracion.", ERROR_);
		p.Pausa();
		return;
	}
	string usuario, password, nombre;
	if (!p.Pedir("Usuario", usuario, 9)) return;
	if (!p.Pedir("Password", password, 9, Validador(), true)) return;
	if (!p.Pedir("Nombre y apellido", nombre, 69, Error_nombre)) return;
	for (size_t i = 0; i < usuarios.size(); i++) {
		const Usuario &u = usuarios[i];
		if (Texto(u.users) == usuario && Texto(u.password) == password && Iguales(Texto(u.apellido_nombre), nombre)) {
			sesion.activa = true;
			sesion.nombre = Texto(u.apellido_nombre);
			sesion.clave = usuario;
			p.Escribir("Inicio de sesion correcto.", EXITO);
			p.Pausa();
			return;
		}
	}
	p.Escribir("Los datos no coinciden. Vuelva a intentar.", ERROR_);
	p.Pausa();
}
