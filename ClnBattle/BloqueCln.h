#pragma once

using namespace CadBattle;

namespace ClnBattle {
	/// Reglas de los bloques: cuales bloquean, cuales detienen proyectiles y que efecto reciben
	public ref class BloqueCln abstract sealed {
	public:
		static bool EsSolido(Bloque^ b);               // bloquea el paso de los tanques
		static bool DetieneProyectil(Bloque^ b);       // detiene los proyectiles
		static void RecibirImpacto(Bloque^ b, bool deJugador);
	};
}
