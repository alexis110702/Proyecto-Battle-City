#include "EnemigoCln.h"
#include "TanqueCln.h"
#include "AzarCln.h"

using namespace CadBattle;
using namespace ClnBattle;

FabricaEnemigo^ EnemigoCln::ElegirFabrica(int nivel) {
	if (fabricaBasico == nullptr) {
		fabricaBasico = gcnew FabricaEnemigoBasico();
		fabricaRapido = gcnew FabricaEnemigoRapido();
		fabricaPesado = gcnew FabricaEnemigoPesado();
	}
	// los tanques pesados aparecen mas en los niveles altos
	int azar = AzarCln::Instancia->Entre(0, 100);
	int pesado = (nivel - 1) * 10;
	if (azar < pesado) return fabricaPesado;
	if (azar < pesado + 20) return fabricaRapido;
	return fabricaBasico;
}

IEstrategiaEnemigo^ EnemigoCln::EstrategiaDe(TipoEnemigo tipo) {
	if (patrulla == nullptr) {
		patrulla = gcnew EstrategiaPatrulla();
		cazador = gcnew EstrategiaCazador();
		asedio = gcnew EstrategiaAsedio();
	}
	if (tipo == TipoEnemigo::Rapido) return cazador;
	if (tipo == TipoEnemigo::Pesado) return asedio;
	return patrulla;
}

void EnemigoCln::Generar(Mapa^ mapa, EstadoJuego^ estado, NotificadorJuego^ eventos) {
	if (mapa->EnemigosPendientes <= 0 || mapa->ColumnasAparicion->Count == 0) return;
	if (mapa->TicksAparicion > 0) {
		mapa->TicksAparicion--;
		return;
	}
	if (mapa->Enemigos->Count >= mapa->MaxSimultaneos) return;

	int col = mapa->ColumnasAparicion[AzarCln::Instancia->Entre(0, mapa->ColumnasAparicion->Count)];
	int x = col * Config::Celda;

	// Factory Method: la fabrica elegida decide que clase de enemigo se construye
	Enemigo^ e = ElegirFabrica(estado->Nivel)->Crear(x, 0);
	if (TanqueCln::EstaBloqueado(mapa, e, x, 0)) return;   // celda ocupada: reintenta en el siguiente tick

	mapa->Enemigos->Add(e);
	mapa->EnemigosPendientes--;
	mapa->TicksAparicion = Config::TicksAparicion;
	eventos->Notificar(TipoEvento::EnemigoAparecio, e, static_cast<int>(e->Tipo));
}

void EnemigoCln::Pensar(Mapa^ mapa, Enemigo^ e) {
	IEstrategiaEnemigo^ estrategia = EstrategiaDe(e->Tipo);   // Strategy

	e->TicksCambio--;
	bool movio = TanqueCln::Mover(mapa, e, e->Dir);
	if (!movio || e->TicksCambio <= 0) {
		e->Dir = estrategia->ElegirDireccion(mapa, e);
		e->TicksCambio = AzarCln::Instancia->Entre(30, 90);
		// si choco con un obstaculo, a veces dispara para abrirse paso
		if (!movio && AzarCln::Instancia->Probabilidad(60)) TanqueCln::Disparar(mapa, e, false);
	}
	if (estrategia->DebeDisparar(mapa, e)) TanqueCln::Disparar(mapa, e, false);
}

void EnemigoCln::AtacarBase(Mapa^ mapa, Enemigo^ e, NotificadorJuego^ eventos) {
	// un tanque enemigo pegado a la base la destruye
	Bloque^ b = mapa->Base;
	if (b != nullptr && b->Activo && b->Intersecta(e->X - 1, e->Y - 1, e->Ancho + 2, e->Alto + 2)) {
		b->Resistencia = 0;
		b->Activo = false;
		eventos->Notificar(TipoEvento::BaseDestruida, b, 0);
	}
}

void EnemigoCln::Actualizar(Mapa^ mapa, EstadoJuego^ estado, NotificadorJuego^ eventos) {
	for (int i = 0; i < mapa->Enemigos->Count; i++) {
		Enemigo^ e = mapa->Enemigos[i];
		if (e->Estado == EstadoTanque::Vivo) {
			if (e->TicksNacimiento > 0) {
				// todavia esta apareciendo: no se mueve ni dispara
				e->TicksNacimiento--;
				continue;
			}
			TanqueCln::ActualizarEfectos(e);
			Pensar(mapa, e);
			AtacarBase(mapa, e, eventos);
		}
		else if (e->Estado == EstadoTanque::Explotando) {
			if (TanqueCln::AvanzarExplosion(e)) {
				e->Estado = EstadoTanque::Destruido;
				e->Activo = false;
			}
		}
	}
}
