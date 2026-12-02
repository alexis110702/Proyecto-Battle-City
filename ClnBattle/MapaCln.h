#pragma once

using namespace CadBattle;

namespace ClnBattle {
	/// Construccion del mapa a partir de los archivos de nivel y limpieza de entidades inactivas
	public ref class MapaCln abstract sealed {
	public:
		static Mapa^ Cargar(int nivel, int vidas, NivelDificultad dificultad);
		static void Limpiar(Mapa^ mapa);
	};
}
