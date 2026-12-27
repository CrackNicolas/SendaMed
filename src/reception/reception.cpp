#include "reception/reception.h"
#include <cstdlib>
#include "data/storage.h"
#include "ui/ui.h"
#include "utils/validations.h"

using std::string;
using std::vector;

namespace {

bool Pedir_medida(Pantalla &p, const string &etiqueta, float &valor, float minimo, float maximo) {
	string texto;
	bool ok = p.Pedir(etiqueta, texto, 8, [&](const string &s) -> string {
		string n = s;
		for (size_t i = 0; i < n.size(); i++)
			if (n[i] == ',') n[i] = '.';
		char *fin;
		double v = strtod(n.c_str(), &fin);
		if (n.empty() || *fin != '\0' || !(v >= minimo && v <= maximo)) return "Valor fuera de rango o no numerico.";
		valor = (float)v;
		return "";
	});
	return ok;
}
// Suma uno al contador del recepcionista y lo guarda en el archivo
void Contar_registro(const string &usuario) {
	vector<Usuario> usuarios = Leer<Usuario>(ARCHIVO_USUARIOS);
	for (size_t i = 0; i < usuarios.size(); i++)
		if (Texto(usuarios[i].users) == usuario) {
			usuarios[i].cantidad_de_registros++;
			Actualizar(ARCHIVO_USUARIOS, i, usuarios[i]);
			return;
		}
}

}  // namespace

void Registrar_paciente(const Sesion &sesion) {
	Pantalla p("REGISTRAR PACIENTE");
	vector<Medico> medicos = Leer<Medico>(ARCHIVO_MEDICOS);
	vector<Paciente> pacientes = Leer<Paciente>(ARCHIVO_PACIENTES);
	vector<Obra_social> obras = Leer<Obra_social>(ARCHIVO_OBRAS);
	if (medicos.empty()) {
		p.Escribir("Primero registre un medico en Administracion.", ERROR_);
		p.Pausa();
		return;
	}
	Paciente x = Paciente();
	string especialidad, nombre, domicilio, localidad, dni, nacimiento;
	if (!p.Pedir("Especialidad del medico", especialidad, 39, [&](const string &s) -> string {
		for (size_t i = 0; i < medicos.size(); i++)
			if (Iguales(Texto(medicos[i].especialidad), s)) return "";
		return "No hay medicos con esa especialidad.";
	})) return;
	if (!p.Pedir("Nombre y apellido", nombre, 79, Error_nombre)) return;
	if (!p.Pedir("Domicilio", domicilio, 79, Error_texto)) return;
	if (!p.Pedir("Localidad", localidad, 79, Error_texto)) return;
	if (!p.Pedir("DNI", dni, 10, [&](const string &s) -> string {
		for (size_t i = 0; i < pacientes.size(); i++)
			if (Texto(pacientes[i].dni) == s) return "Ya hay un paciente con ese DNI.";
		return Error_dni(s);
	})) return;
	if (!p.Pedir("Fecha de nacimiento (DD/MM/AAAA)", nacimiento, 10, [&](const string &s) -> string {
		if (!Leer_fecha(s, x.fecha_nacimiento)) return "Fecha no valida.";
		return Orden(x.fecha_nacimiento) > Orden(Hoy()) ? "La fecha no puede ser futura." : "";
	})) return;
	if (!Pedir_medida(p, "Altura en metros (ej. 1,70)", x.altura, 0.3f, 2.6f)) return;
	if (!Pedir_medida(p, "Peso en kg", x.peso, 0.5f, 400)) return;
	if (!p.Confirmar("Tiene obra social?", x.obra_social)) return;
	if (x.obra_social && obras.empty()) {
		p.Escribir("No hay obras sociales registradas. Se carga sin obra social.", ERROR_);
		x.obra_social = false;
	}
	if (x.obra_social) {
		string obra, afiliado;
		string disponibles = "Disponibles:";
		for (size_t i = 0; i < obras.size(); i++) disponibles += " " + Texto(obras[i].nombre) + (i + 1 < obras.size() ? "," : "");
		p.Escribir(disponibles, TENUE);
		if (!p.Pedir("Obra social", obra, 19, [&](const string &s) -> string {
			for (size_t i = 0; i < obras.size(); i++)
				if (Iguales(Texto(obras[i].nombre), s)) return "";
			return "Esa obra social no esta registrada.";
		})) return;
		if (!p.Pedir("Numero de afiliado", afiliado, 19, Error_numero)) return;
		Copiar(x.nombre_obra_social, Minusculas(obra));
		Copiar(x.numero_de_afiliado, afiliado);
	}
	Copiar(x.especialidad_del_medico, especialidad);
	Copiar(x.apellido_nombre, nombre);
	Copiar(x.domicilio, domicilio);
	Copiar(x.localidad, localidad);
	Copiar(x.dni, dni);
	x.nro_paciente = 1;
	for (size_t i = 0; i < pacientes.size(); i++)
		if (pacientes[i].nro_paciente >= x.nro_paciente) x.nro_paciente = pacientes[i].nro_paciente + 1;
	if (Agregar(ARCHIVO_PACIENTES, x)) {
		Contar_registro(sesion.clave);
		p.Escribir("Paciente registrado con el numero " + std::to_string(x.nro_paciente) + ".", EXITO);
	} else {
		p.Escribir("No se pudo guardar el archivo.", ERROR_);
	}
	p.Pausa();
}

void Registrar_turno() {
	Pantalla p("REGISTRAR TURNO");
	vector<Medico> medicos = Leer<Medico>(ARCHIVO_MEDICOS);
	vector<Paciente> pacientes = Leer<Paciente>(ARCHIVO_PACIENTES);
	vector<Turno> turnos = Leer<Turno>(ARCHIVO_TURNOS);
	if (medicos.empty() || pacientes.empty()) {
		p.Escribir("Se necesita al menos un medico y un paciente registrados.", ERROR_);
		p.Pausa();
		return;
	}
	string matricula, dni, texto;
	size_t m = 0, k = 0;
	if (!p.Pedir("Matricula del medico", matricula, 19, [&](const string &s) -> string {
		for (m = 0; m < medicos.size(); m++)
			if (Texto(medicos[m].matricula) == s) return "";
		return "No existe un medico con esa matricula.";
	})) return;
	if (!p.Pedir("DNI del paciente", dni, 10, [&](const string &s) -> string {
		for (k = 0; k < pacientes.size(); k++)
			if (Texto(pacientes[k].dni) == s) return "";
		return "No hay un paciente con ese DNI. Registrelo primero.";
	})) return;
	const Atencion &a = medicos[m].dia_atencion;
	const int atiende[7] = {a.lunes, a.martes, a.miercoles, a.jueves, a.viernes, a.sabado, 0};
	string dias = "Atiende:";
	for (int i = 0; i < 7; i++)
		if (atiende[i]) dias += string(" ") + DIAS[i];
	if (dias == "Atiende:") {
		p.Escribir("Este medico no tiene dias de atencion cargados.", ERROR_);
		p.Pausa();
		return;
	}
	string obra = Texto(pacientes[k].nombre_obra_social);
	p.Escribir("Medico: " + Texto(medicos[m].apellido_nombre), TENUE);
	p.Escribir("Paciente: " + Texto(pacientes[k].apellido_nombre) + " - Obra social: " +
	           (pacientes[k].obra_social ? obra : "no tiene"), TENUE);
	p.Escribir(dias + " (excepto feriados)", TENUE);
	Fecha fecha = Fecha();
	if (!p.Pedir("Fecha del turno (DD/MM/AAAA)", texto, 10, [&](const string &s) -> string {
		if (!Leer_fecha(s, fecha)) return "Fecha no valida.";
		if (Orden(fecha) < Orden(Hoy())) return "La fecha ya paso.";
		if (!atiende[Dia_semana(fecha)]) return string("El medico no atiende los ") + DIAS[Dia_semana(fecha)] + ".";
		for (size_t i = 0; i < turnos.size(); i++)
			if (Orden(turnos[i].fecha_turno) == Orden(fecha) && Texto(turnos[i].matricula) == matricula &&
			    Texto(turnos[i].dni_del_paciente) == dni)
				return "Ese turno ya esta registrado.";
		return "";
	})) return;
	Turno t = Turno();
	Copiar(t.matricula, matricula);
	Copiar(t.dni_del_paciente, dni);
	Copiar(t.obra_social, obra);
	t.fecha_turno = fecha;
	bool ok = Agregar(ARCHIVO_TURNOS, t);
	p.Escribir(ok ? "Turno registrado correctamente." : "No se pudo guardar el archivo.", ok ? EXITO : ERROR_);
	p.Pausa();
}

void Listado_por_obra_social() {
	Pantalla p("ATENCIONES POR OBRA SOCIAL Y MEDICO");
	string especialidad, obra;
	if (!p.Pedir("Especialidad del medico", especialidad, 39, Error_nombre)) return;
	if (!p.Pedir("Nombre de la obra social", obra, 19, Error_texto)) return;
	vector<Paciente> pacientes = Leer<Paciente>(ARCHIVO_PACIENTES);
	int cantidad = 0;
	for (size_t i = 0; i < pacientes.size(); i++)
		if (Iguales(Texto(pacientes[i].nombre_obra_social), obra) &&
		    Iguales(Texto(pacientes[i].especialidad_del_medico), especialidad)) {
			p.Escribir(std::to_string(++cantidad) + ". " + Texto(pacientes[i].apellido_nombre) + " - DNI " +
			           Texto(pacientes[i].dni), DESTACADO);
		}
	p.Escribir(cantidad ? "Total: " + std::to_string(cantidad) : "No se encontraron resultados.", cantidad ? EXITO : ERROR_);
	p.Pausa();
}
