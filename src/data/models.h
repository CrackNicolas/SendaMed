// Estructuras que se guardan en binario en los .dat.
// No cambiar campos, tamanos ni orden: se romperian los datos ya guardados.
#ifndef MODELS_H
#define MODELS_H

struct Fecha { int DD, MM, AAAA; };

struct Paciente {
	char apellido_nombre[80], domicilio[80], dni[20], localidad[80], nombre_obra_social[20], numero_de_afiliado[20], especialidad_del_medico[40];
	Fecha fecha_nacimiento;
	float altura, peso;
	bool obra_social;
	int atendido, nro_paciente;
};

struct Atencion { int lunes, martes, miercoles, jueves, viernes, sabado, domingo; };

struct Medico {
	char apellido_nombre[80], especialidad[80], matricula[20], password[15];
	int horas;
	Atencion dia_atencion;
};

struct Turno {
	char matricula[20], dni_del_paciente[20], obra_social[10];
	Fecha fecha_turno;
};

struct Usuario {
	int cantidad_de_registros;
	char users[10], password[10], apellido_nombre[70];
};

struct Obra_social {
	char nombre[70];
	float monto;
};

struct Evolucion {
	Paciente paciente;
	char registro_evolucion_paciente[300];
};

#endif
