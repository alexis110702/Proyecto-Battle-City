#pragma once

using namespace CadBattle;

namespace ClnBattle {
	// =====================================================================
	//  PATRON FACTORY METHOD (creacional)
	//  FabricaEnemigo define el algoritmo comun de creacion (Crear) y delega en
	//  las subclases la decision de QUE enemigo construir (CrearEnemigo).
	//  Para agregar un nuevo tipo de enemigo basta con una nueva fabrica:
	//  EnemigoCln no cambia (principio abierto/cerrado).
	// =====================================================================

	/// Creador abstracto
	public ref class FabricaEnemigo abstract {
	public:
		/// Operacion comun a todas las fabricas: crea el enemigo y lo deja listo para aparecer
		Enemigo^ Crear(int x, int y) {
			Enemigo^ e = CrearEnemigo(x, y);       // <- el "factory method"
			e->Dir = Direccion::Abajo;
			e->TicksNacimiento = Config::TicksNacimiento;
			e->TicksCambio = 0;
			return e;
		}

	protected:
		virtual Enemigo^ CrearEnemigo(int x, int y) abstract;
	};

	/// Creador concreto: tanque basico (lento, 1 impacto, 100 pts)
	public ref class FabricaEnemigoBasico : public FabricaEnemigo {
	protected:
		virtual Enemigo^ CrearEnemigo(int x, int y) override {
			Enemigo^ e = gcnew Enemigo(x, y, TipoEnemigo::Basico);
			e->VelocidadBase = 2;
			e->Velocidad = 2;
			e->Resistencia = 1;
			e->Recarga = 45;
			e->Puntos = 100;
			return e;
		}
	};

	/// Creador concreto: tanque rapido (veloz, 1 impacto, 200 pts)
	public ref class FabricaEnemigoRapido : public FabricaEnemigo {
	protected:
		virtual Enemigo^ CrearEnemigo(int x, int y) override {
			Enemigo^ e = gcnew Enemigo(x, y, TipoEnemigo::Rapido);
			e->VelocidadBase = 4;
			e->Velocidad = 4;
			e->Resistencia = 1;
			e->Recarga = 40;
			e->Puntos = 200;
			return e;
		}
	};

	/// Creador concreto: tanque pesado (lento, 3 impactos, 300 pts)
	public ref class FabricaEnemigoPesado : public FabricaEnemigo {
	protected:
		virtual Enemigo^ CrearEnemigo(int x, int y) override {
			Enemigo^ e = gcnew Enemigo(x, y, TipoEnemigo::Pesado);
			e->VelocidadBase = 2;
			e->Velocidad = 2;
			e->Resistencia = 3;
			e->Recarga = 50;
			e->Puntos = 300;
			return e;
		}
	};
}
