#pragma once
#include "FabricaEnemigoCln.h"
#include "EstrategiaEnemigoCln.h"
#include "ObservadorCln.h"

using namespace CadBattle;

namespace ClnBattle {
	/// Generacion progresiva y comportamiento automatico de los tanques enemigos.
	/// - Usa FABRICAS (Factory Method) para crear cada tipo de enemigo.
	/// - Es el CONTEXTO del patron Strategy: delega la decision de movimiento y disparo.
	public ref class EnemigoCln abstract sealed {
	public:
		static void Generar(Mapa^ mapa, EstadoJuego^ estado, NotificadorJuego^ eventos);
		static void Actualizar(Mapa^ mapa, EstadoJuego^ estado, NotificadorJuego^ eventos);
		static IEstrategiaEnemigo^ EstrategiaDe(TipoEnemigo tipo);
	private:
		static FabricaEnemigo^ ElegirFabrica(int nivel);
		static void Pensar(Mapa^ mapa, Enemigo^ e);
		static void AtacarBase(Mapa^ mapa, Enemigo^ e, NotificadorJuego^ eventos);

		static FabricaEnemigo^ fabricaBasico;
		static FabricaEnemigo^ fabricaRapido;
		static FabricaEnemigo^ fabricaPesado;
		static IEstrategiaEnemigo^ patrulla;
		static IEstrategiaEnemigo^ cazador;
		static IEstrategiaEnemigo^ asedio;
	};
}
