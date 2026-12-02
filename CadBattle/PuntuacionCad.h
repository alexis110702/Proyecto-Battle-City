#pragma once
#include "Puntuacion.h"

namespace CadBattle {
	using namespace System;
	using namespace System::Collections::Generic;

	/// Acceso a datos: guarda y consulta las puntuaciones en "puntuaciones.txt"
	/// Formato de cada linea: fecha;nivel;puntos;nombre  (el nombre es opcional)
	public ref class PuntuacionCad abstract sealed {
	public:
		static void Guardar(int nivel, int puntuacion);
		static void Guardar(String^ nombre, int nivel, int puntuacion);
		static int Mejor();
		static List<Puntuacion^>^ Mejores(int cantidad);
	private:
		static String^ Ruta();
		static List<Puntuacion^>^ LeerTodas();
	};
}
