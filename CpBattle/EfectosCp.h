#pragma once

namespace CpBattle {
	using namespace System;
	using namespace System::Drawing;
	using namespace System::Collections::Generic;
	using namespace CadBattle;
	using namespace ClnBattle;

	/// Texto que sube y se desvanece (ej. "+200" al destruir un enemigo)
	ref class TextoFlotante {
	public:
		String^ Texto;
		float X;
		float Y;
		int Vida;
		int VidaMax;
		Color Tinte;
		bool Grande;
	};

	/// Chispa / escombro que sale despedido y cae
	ref class Particula {
	public:
		float X;
		float Y;
		float VX;
		float VY;
		int Vida;
		int VidaMax;
		float Tam;
		Color Tinte;
	};

	/// OBSERVADOR CONCRETO de la capa de presentacion (patron Observer).
	/// Recibe los eventos que publica la capa de negocio y los convierte en
	/// retroalimentacion visual: puntos flotantes, chispas, temblor y destellos.
	/// La logica del juego nunca sabe que esta clase existe.
	public ref class EfectosCp : public IObservadorJuego {
	public:
		property float TemblorX { float get() { return temblorX; } }
		property float TemblorY { float get() { return temblorY; } }
		property int Destello { int get() { return destello; } }          // destello rojo (daño)
		property int DestelloBueno { int get() { return destelloBueno; } } // destello claro (power-up)

		EfectosCp() {
			textos = gcnew List<TextoFlotante^>();
			particulas = gcnew List<Particula^>();
			fuente = gcnew Font(L"Consolas", 15.0f, FontStyle::Bold, GraphicsUnit::Pixel);
			fuenteGrande = gcnew Font(L"Consolas", 20.0f, FontStyle::Bold, GraphicsUnit::Pixel);
			centro = gcnew StringFormat();
			centro->Alignment = StringAlignment::Center;
			centro->LineAlignment = StringAlignment::Center;
			Limpiar();
		}

		// ------------------------------------------------------------------
		//  Observer: reaccion a cada evento del juego
		// ------------------------------------------------------------------
		virtual void AlOcurrir(EventoJuego^ e) {
			switch (e->Tipo) {
			case TipoEvento::EnemigoDestruido:
				AgregarTexto(String::Format(L"+{0}", e->Valor), e->X, e->Y, Color::FromArgb(255, 200, 61), false);
				Chispas(e->X, e->Y, Color::FromArgb(255, 150, 40), 16, 4.0f);
				Temblar(4.0f);
				break;
			case TipoEvento::EnemigoGolpeado:
				Chispas(e->X, e->Y, Color::FromArgb(200, 210, 230), 8, 3.0f);
				AgregarTexto(L"¡CLANK!", e->X, e->Y - 10, Color::FromArgb(200, 210, 230), false);
				break;
			case TipoEvento::JugadorGolpeado:
				Chispas(e->X, e->Y, Color::FromArgb(255, 77, 94), 18, 4.5f);
				Temblar(10.0f);
				destello = 14;
				AgregarTexto(L"-1 VIDA", e->X, e->Y - 10, Color::FromArgb(255, 77, 94), true);
				break;
			case TipoEvento::JugadorReaparecio:
				AgregarTexto(L"¡DE VUELTA!", e->X, e->Y - 24, Color::FromArgb(61, 220, 255), false);
				break;
			case TipoEvento::PowerUpRecogido:
				AgregarTexto(NombrePowerUp(e->Valor), e->X, e->Y - 10, Color::FromArgb(61, 220, 255), true);
				Chispas(e->X, e->Y, Color::FromArgb(61, 220, 255), 14, 3.0f);
				destelloBueno = 8;
				break;
			case TipoEvento::LadrilloDestruido:
				Chispas(e->X, e->Y, Color::FromArgb(190, 80, 20), 7, 2.5f);
				break;
			case TipoEvento::Combo:
				AgregarTexto(String::Format(L"COMBO x{0}!", e->Valor), e->X, e->Y - 22, Color::FromArgb(255, 110, 230), true);
				Temblar(5.0f);
				break;
			case TipoEvento::AceroGolpeado:
				Chispas(e->X, e->Y, Color::FromArgb(220, 230, 255), 5, 2.5f);
				break;
			case TipoEvento::BaseDestruida:
				Chispas(e->X, e->Y, Color::FromArgb(255, 120, 40), 30, 6.0f);
				Temblar(16.0f);
				destello = 26;
				break;
			default:
				break;
			}
		}

		static String^ NombrePowerUp(int efecto) {
			TipoPowerUp t = static_cast<TipoPowerUp>(efecto);
			if (t == TipoPowerUp::Velocidad) return L"¡VELOCIDAD!";
			if (t == TipoPowerUp::Resistencia) return L"¡ESCUDO!";
			return L"¡DOBLE DISPARO!";
		}

		// ------------------------------------------------------------------
		//  Animacion
		// ------------------------------------------------------------------
		void Actualizar() {
			for (int i = textos->Count - 1; i >= 0; i--) {
				TextoFlotante^ t = textos[i];
				t->Y -= 0.9f;
				t->Vida--;
				if (t->Vida <= 0) textos->RemoveAt(i);
			}
			for (int i = particulas->Count - 1; i >= 0; i--) {
				Particula^ p = particulas[i];
				p->X += p->VX;
				p->Y += p->VY;
				p->VX *= 0.92f;
				p->VY = p->VY * 0.92f + 0.15f;    // un poco de gravedad
				p->Vida--;
				if (p->Vida <= 0) particulas->RemoveAt(i);
			}
			if (intensidad > 0.3f) {
				temblorX = (float)(AzarCln::Instancia->Entre(-100, 101)) / 100.0f * intensidad;
				temblorY = (float)(AzarCln::Instancia->Entre(-100, 101)) / 100.0f * intensidad;
				intensidad *= 0.85f;
			}
			else {
				intensidad = 0.0f;
				temblorX = 0.0f;
				temblorY = 0.0f;
			}
			if (destello > 0) destello--;
			if (destelloBueno > 0) destelloBueno--;
		}

		void Dibujar(Graphics^ g) {
			for each (Particula^ p in particulas) {
				int alfa = 255 * p->Vida / p->VidaMax;
				SolidBrush^ b = gcnew SolidBrush(Color::FromArgb(alfa, p->Tinte));
				g->FillRectangle(b, p->X - p->Tam / 2, p->Y - p->Tam / 2, p->Tam, p->Tam);
				delete b;
			}
			for each (TextoFlotante^ t in textos) {
				int alfa = Math::Min(255, 255 * t->Vida * 2 / t->VidaMax);
				Font^ f = t->Grande ? fuenteGrande : fuente;
				RectangleF zona = RectangleF(t->X - 120.0f, t->Y - 15.0f, 240.0f, 30.0f);
				SolidBrush^ sombra = gcnew SolidBrush(Color::FromArgb(alfa, 0, 0, 0));
				SolidBrush^ color = gcnew SolidBrush(Color::FromArgb(alfa, t->Tinte));
				RectangleF zonaSombra = zona;
				zonaSombra.Offset(2.0f, 2.0f);
				g->DrawString(t->Texto, f, sombra, zonaSombra, centro);
				g->DrawString(t->Texto, f, color, zona, centro);
				delete sombra;
				delete color;
			}
		}

		void Limpiar() {
			textos->Clear();
			particulas->Clear();
			intensidad = 0.0f;
			temblorX = 0.0f;
			temblorY = 0.0f;
			destello = 0;
			destelloBueno = 0;
		}

	private:
		List<TextoFlotante^>^ textos;
		List<Particula^>^ particulas;
		Font^ fuente;
		Font^ fuenteGrande;
		StringFormat^ centro;
		float intensidad;
		float temblorX;
		float temblorY;
		int destello;
		int destelloBueno;

		void AgregarTexto(String^ texto, int x, int y, Color tinte, bool grande) {
			TextoFlotante^ t = gcnew TextoFlotante();
			t->Texto = texto;
			t->X = (float)x;
			t->Y = (float)y;
			t->VidaMax = 45;
			t->Vida = 45;
			t->Tinte = tinte;
			t->Grande = grande;
			textos->Add(t);
		}

		void Chispas(int x, int y, Color tinte, int cantidad, float fuerza) {
			for (int i = 0; i < cantidad; i++) {
				Particula^ p = gcnew Particula();
				double angulo = AzarCln::Instancia->Entre(0, 360) * Math::PI / 180.0;
				float rapidez = fuerza * (float)AzarCln::Instancia->Entre(40, 101) / 100.0f;
				p->X = (float)x;
				p->Y = (float)y;
				p->VX = (float)Math::Cos(angulo) * rapidez;
				p->VY = (float)Math::Sin(angulo) * rapidez;
				p->VidaMax = AzarCln::Instancia->Entre(18, 34);
				p->Vida = p->VidaMax;
				p->Tam = (float)AzarCln::Instancia->Entre(3, 7);
				p->Tinte = tinte;
				particulas->Add(p);
			}
		}

		void Temblar(float fuerza) {
			if (fuerza > intensidad) intensidad = fuerza;
		}
	};
}
