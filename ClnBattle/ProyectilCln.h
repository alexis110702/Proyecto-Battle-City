#pragma once
#include "ObservadorCln.h"

using namespace CadBattle;

namespace ClnBattle {
	/// Desplazamiento de proyectiles y deteccion de colisiones con las demas entidades
	public ref class ProyectilCln abstract sealed {
	public:
		static void Actualizar(Mapa^ mapa, EstadoJuego^ estado, NotificadorJuego^ eventos);
	private:
		static bool ImpactarBloques(Mapa^ mapa, Proyectil^ p, NotificadorJuego^ eventos);
		static void ImpactarTanques(Mapa^ mapa, EstadoJuego^ estado, Proyectil^ p, NotificadorJuego^ eventos);
	};
}
