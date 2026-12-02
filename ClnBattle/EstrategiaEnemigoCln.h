#pragma once

using namespace CadBattle;

namespace ClnBattle {
	// =====================================================================
	//  PATRON STRATEGY (comportamiento)
	//  Cada tipo de enemigo tiene una "inteligencia" distinta e intercambiable.
	//  EnemigoCln (contexto) no sabe COMO decide cada tanque: solo le pide a la
	//  estrategia que elija direccion y si debe disparar.
	// =====================================================================

	/// Estrategia abstracta
	public interface class IEstrategiaEnemigo {
		property System::String^ Nombre { System::String^ get(); }
		Direccion ElegirDireccion(Mapa^ mapa, Enemigo^ e);
		bool DebeDisparar(Mapa^ mapa, Enemigo^ e);
	};

	/// Basico: patrulla al azar con tendencia a bajar hacia la base
	public ref class EstrategiaPatrulla : public IEstrategiaEnemigo {
	public:
		virtual property System::String^ Nombre { System::String^ get() { return L"Patrulla"; } }
		virtual Direccion ElegirDireccion(Mapa^ mapa, Enemigo^ e);
		virtual bool DebeDisparar(Mapa^ mapa, Enemigo^ e);
	};

	/// Rapido: persigue al jugador y le dispara cuando lo tiene alineado
	public ref class EstrategiaCazador : public IEstrategiaEnemigo {
	public:
		virtual property System::String^ Nombre { System::String^ get() { return L"Cazador"; } }
		virtual Direccion ElegirDireccion(Mapa^ mapa, Enemigo^ e);
		virtual bool DebeDisparar(Mapa^ mapa, Enemigo^ e);
	};

	/// Pesado: avanza directo hacia la base rompiendo ladrillos en el camino
	public ref class EstrategiaAsedio : public IEstrategiaEnemigo {
	public:
		virtual property System::String^ Nombre { System::String^ get() { return L"Asedio"; } }
		virtual Direccion ElegirDireccion(Mapa^ mapa, Enemigo^ e);
		virtual bool DebeDisparar(Mapa^ mapa, Enemigo^ e);
	};
}
