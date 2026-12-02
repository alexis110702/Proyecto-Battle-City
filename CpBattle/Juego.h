#pragma once
#include "EfectosCp.h"
#include "SonidoCp.h"

namespace CpBattle {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Collections::Generic;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Drawing::Drawing2D;
	using namespace System::Drawing::Imaging;
	using namespace System::Drawing::Text;
	using namespace System::IO;
	using namespace CadBattle;
	using namespace ClnBattle;

	/// <summary>
	/// Capa de presentacion. Solo hace tres cosas:
	///   1) traduce el teclado en comandos para FachadaJuego (patron Facade),
	///   2) dibuja lo que la fachada le informa segun la fase actual (patron State),
	///   3) muestra efectos visuales a partir de los eventos del juego (patron Observer).
	/// No contiene reglas del juego: todas estan en ClnBattle.
	/// </summary>
	public ref class Juego : public System::Windows::Forms::Form
	{
	public:
		Juego(void)
		{
			InitializeComponent();
			this->SetStyle(ControlStyles::AllPaintingInWmPaint | ControlStyles::UserPaint
				| ControlStyles::OptimizedDoubleBuffer | ControlStyles::ResizeRedraw, true);

			teclas = gcnew List<Direccion>();
			retenidas = gcnew List<Keys>();
			pinceles = gcnew Dictionary<int, SolidBrush^>();
			disparando = false;
			pantallaCompleta = false;
			reloj = 0;
			fundido = 0;
			ticksJugando = 0;

			// tipografia (en pixeles para que no dependa de los DPI del monitor)
			fuenteTitulo = gcnew FontFamily(L"Consolas");
			fuenteMini = gcnew System::Drawing::Font(L"Consolas", 11.0f, FontStyle::Regular, GraphicsUnit::Pixel);
			fuenteChica = gcnew System::Drawing::Font(L"Consolas", 13.0f, FontStyle::Bold, GraphicsUnit::Pixel);
			fuenteNormal = gcnew System::Drawing::Font(L"Consolas", 16.0f, FontStyle::Bold, GraphicsUnit::Pixel);
			fuenteDato = gcnew System::Drawing::Font(L"Consolas", 24.0f, FontStyle::Bold, GraphicsUnit::Pixel);
			fuenteGrande = gcnew System::Drawing::Font(L"Consolas", 34.0f, FontStyle::Bold, GraphicsUnit::Pixel);
			fuenteEnorme = gcnew System::Drawing::Font(L"Consolas", 72.0f, FontStyle::Bold, GraphicsUnit::Pixel);

			centro = gcnew StringFormat();
			centro->Alignment = StringAlignment::Center;
			centro->LineAlignment = StringAlignment::Center;
			derecha = gcnew StringFormat();
			derecha->Alignment = StringAlignment::Far;
			derecha->LineAlignment = StringAlignment::Near;

			// tintes para distinguir a los enemigos de un vistazo
			tinteRapido = CrearTinte(1.15f, 0.55f, 0.50f, 1.0f);
			tintePesado3 = CrearTinte(0.55f, 1.10f, 0.60f, 1.0f);
			tintePesado2 = CrearTinte(1.15f, 1.05f, 0.45f, 1.0f);
			tintePesado1 = CrearTinte(1.20f, 0.70f, 0.35f, 1.0f);
			tinteGris = CrearTinte(0.55f, 0.60f, 0.70f, 1.0f);
		}

	protected:
		~Juego()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::ComponentModel::IContainer^ components;
	private: System::Windows::Forms::Timer^ temporizador;

	private:
		// ---- tamano del lienzo virtual (se escala a la ventana) ----
		literal int AnchoLienzo = 760;
		literal int AltoLienzo = 520;
		literal int AnchoMapa = 520;

		// ---- capa de negocio: un solo punto de acceso (Facade) ----
		FachadaJuego^ juego;
		EfectosCp^ efectos;            // observador: efectos visuales
		SonidoCp^ sonido;              // observador: efectos de sonido
		FasePartida ultimaFase;

		// ---- entrada de teclado ----
		List<Direccion>^ teclas;       // direcciones presionadas; manda la ultima
		List<Keys>^ retenidas;           // evita que la repeticion automatica dispare comandos
		bool disparando;
		bool pantallaCompleta;

		// ---- dibujo ----
		int reloj;
		int fundido;                   // ticks restantes del fundido entre pantallas
		int ticksJugando;              // tiempo jugado en el nivel (para los consejos del tutorial)
		Bitmap^ imgTanques;
		Bitmap^ imgBloques;
		Bitmap^ imgExplosion;
		Bitmap^ imgPowerUps;
		Bitmap^ imgBase;
		Bitmap^ imgTrofeo;
		FontFamily^ fuenteTitulo;
		System::Drawing::Font^ fuenteMini;
		System::Drawing::Font^ fuenteChica;
		System::Drawing::Font^ fuenteNormal;
		System::Drawing::Font^ fuenteDato;
		System::Drawing::Font^ fuenteGrande;
		System::Drawing::Font^ fuenteEnorme;
		StringFormat^ centro;
		StringFormat^ derecha;
		Dictionary<int, SolidBrush^>^ pinceles;
		ImageAttributes^ tinteRapido;
		ImageAttributes^ tintePesado3;
		ImageAttributes^ tintePesado2;
		ImageAttributes^ tintePesado1;
		ImageAttributes^ tinteGris;

		// ---- paleta de colores ----
		static initonly Color CFondo = Color::FromArgb(11, 15, 26);
		static initonly Color CPanel = Color::FromArgb(20, 27, 45);
		static initonly Color CPanelClaro = Color::FromArgb(32, 42, 66);
		static initonly Color CBorde = Color::FromArgb(52, 66, 100);
		static initonly Color CTexto = Color::FromArgb(230, 234, 242);
		static initonly Color CApagado = Color::FromArgb(138, 148, 168);
		static initonly Color CDorado = Color::FromArgb(255, 200, 61);
		static initonly Color CCian = Color::FromArgb(61, 220, 255);
		static initonly Color CRojo = Color::FromArgb(255, 77, 94);
		static initonly Color CVerde = Color::FromArgb(74, 222, 128);
		static initonly Color CMagenta = Color::FromArgb(255, 110, 230);

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Metodo necesario para admitir el Disenador. No se puede modificar
		/// el contenido de este metodo con el editor de codigo.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->temporizador = (gcnew System::Windows::Forms::Timer(this->components));
			this->SuspendLayout();
			//
			// temporizador
			//
			this->temporizador->Interval = 30;
			this->temporizador->Tick += gcnew System::EventHandler(this, &Juego::temporizador_Tick);
			//
			// Juego
			//
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::None;
			this->BackColor = System::Drawing::Color::Black;
			this->ClientSize = System::Drawing::Size(1140, 780);
			this->DoubleBuffered = true;
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
			this->KeyPreview = true;
			this->MinimumSize = System::Drawing::Size(640, 480);
			this->Name = L"Juego";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Battle City";
			this->Load += gcnew System::EventHandler(this, &Juego::Juego_Load);
			this->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &Juego::Juego_Paint);
			this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &Juego::Juego_KeyDown);
			this->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &Juego::Juego_KeyUp);
			this->Deactivate += gcnew System::EventHandler(this, &Juego::Juego_Deactivate);
			this->ResumeLayout(false);

		}
#pragma endregion

	// ======================================================================
	//  Inicio
	// ======================================================================
	private: System::Void Juego_Load(System::Object^ sender, System::EventArgs^ e) {
		try {
			// si la pantalla es chica, la ventana se ajusta para que entre completa
			System::Drawing::Rectangle area = Screen::FromControl(this)->WorkingArea;
			if (this->Width > area.Width || this->Height > area.Height) {
				this->ClientSize = System::Drawing::Size(AnchoLienzo, AltoLienzo);
				this->CenterToScreen();
			}

			CargarImagenes();
			CrearIcono();
			juego = gcnew FachadaJuego();
			efectos = gcnew EfectosCp();
			sonido = gcnew SonidoCp(Path::Combine(AppDomain::CurrentDomain->BaseDirectory, L"sonidos"));
			sonido->Activo = juego->SonidoActivo;
			// la presentacion se suscribe con DOS observadores independientes (patron Observer)
			juego->Eventos->Suscribir(efectos);
			juego->Eventos->Suscribir(sonido);
			ultimaFase = juego->Fase;
			fundido = 12;
			temporizador->Start();
		}
		catch (Exception^ ex) {
			temporizador->Stop();
			MessageBox::Show(L"No se pudo iniciar el juego:\n" + ex->Message, L"Battle City",
				MessageBoxButtons::OK, MessageBoxIcon::Error);
			this->Close();
		}
	}

	private: void CargarImagenes() {
		String^ carpeta = Path::Combine(AppDomain::CurrentDomain->BaseDirectory, L"imagenes");
		imgTanques = gcnew Bitmap(Path::Combine(carpeta, L"tanques_atlas.png"));
		imgBloques = gcnew Bitmap(Path::Combine(carpeta, L"bloques_atlas.png"));
		imgExplosion = gcnew Bitmap(Path::Combine(carpeta, L"explosion_atlas.png"));
		imgPowerUps = gcnew Bitmap(Path::Combine(carpeta, L"powerups_atlas.png"));
		imgBase = gcnew Bitmap(Path::Combine(carpeta, L"base.png"));
		imgTrofeo = gcnew Bitmap(Path::Combine(carpeta, L"trofeo.png"));
	}

	/// Icono de la ventana y de la barra de tareas: el tanque del jugador
	private: void CrearIcono() {
		try {
			Bitmap^ bmp = gcnew Bitmap(32, 32);
			Graphics^ g = Graphics::FromImage(bmp);
			g->InterpolationMode = InterpolationMode::NearestNeighbor;
			DibujarSprite(g, imgTanques, 0, 0, 0, 0, 32);
			delete g;
			this->Icon = System::Drawing::Icon::FromHandle(bmp->GetHicon());
		}
		catch (Exception^) {
		}
	}

	// ======================================================================
	//  Ciclo: cada 30 ms se envia la entrada a la fachada y se redibuja
	// ======================================================================
	private: System::Void temporizador_Tick(System::Object^ sender, System::EventArgs^ e) {
		reloj++;
		int dir = -1;
		if (teclas->Count > 0) dir = static_cast<int>(teclas[teclas->Count - 1]);

		juego->Tick(dir, disparando);
		sonido->Activo = juego->SonidoActivo;

		FasePartida fase = juego->Fase;
		if (fase != ultimaFase) {
			CambioDeFase(ultimaFase, fase);
			ultimaFase = fase;
		}
		if (fase == FasePartida::Jugando) ticksJugando++;
		if (fase != FasePartida::Pausa) efectos->Actualizar();
		sonido->Actualizar();
		if (fundido > 0) fundido--;
		this->Invalidate();
	}

	/// Transicion entre pantallas: fundido desde negro + jingle de cada momento
	private: void CambioDeFase(FasePartida anterior, FasePartida nueva) {
		bool desdePausa = (anterior == FasePartida::Pausa && nueva == FasePartida::Jugando);
		if (!desdePausa && nueva != FasePartida::Pausa) fundido = 10;
		if (nueva == FasePartida::Menu || nueva == FasePartida::Preparando) efectos->Limpiar();
		if (nueva == FasePartida::Preparando) {
			ticksJugando = 0;
			sonido->Interfaz(L"inicio", 30);
		}
		else if (nueva == FasePartida::Pausa) sonido->Interfaz(L"pausa", 4);
		else if (nueva == FasePartida::NivelCompletado) sonido->Interfaz(L"nivel", 30);
		else if (nueva == FasePartida::Victoria) sonido->Interfaz(L"victoria", 50);
		else if (nueva == FasePartida::Derrota) sonido->Interfaz(L"derrota", 50);
	}

	/// true en las pantallas que muestran una lista de opciones navegable con flechas
	private: bool HayMenu() {
		FasePartida f = juego->Fase;
		if (juego->PidiendoIniciales) return false;
		return f == FasePartida::Menu || f == FasePartida::Pausa || f == FasePartida::Victoria || f == FasePartida::Derrota;
	}

	// ======================================================================
	//  Teclado -> comandos de la fachada
	// ======================================================================
	private: void Presionar(Direccion d) {
		if (!teclas->Contains(d)) teclas->Add(d);
	}
	private: void Soltar(Direccion d) {
		teclas->Remove(d);
	}

	private: void NavegarMenu(int dx, int dy) {
		juego->Navegar(dx, dy);
		sonido->Activo = juego->SonidoActivo;
		sonido->Interfaz(L"navegar", 0);
	}

	private: System::Void Juego_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) {
		if (juego == nullptr) return;
		bool primeraVez = !retenidas->Contains(e->KeyCode);   // false si es repeticion automatica
		if (primeraVez) retenidas->Add(e->KeyCode);
		e->Handled = true;
		e->SuppressKeyPress = true;

		if (e->KeyCode == Keys::F11 || (e->Alt && e->KeyCode == Keys::Enter)) {
			if (primeraVez) AlternarPantallaCompleta();
			return;
		}

		// escribiendo iniciales para el ranking
		if (juego->PidiendoIniciales) {
			if (e->KeyCode >= Keys::A && e->KeyCode <= Keys::Z)
				juego->EscribirLetra(static_cast<wchar_t>(L'A' + (static_cast<int>(e->KeyCode) - static_cast<int>(Keys::A))));
			else if (e->KeyCode >= Keys::D0 && e->KeyCode <= Keys::D9)
				juego->EscribirLetra(static_cast<wchar_t>(L'0' + (static_cast<int>(e->KeyCode) - static_cast<int>(Keys::D0))));
			else if (e->KeyCode == Keys::Back) juego->BorrarLetra();
			else if (e->KeyCode == Keys::Enter && primeraVez) {
				sonido->Interfaz(L"seleccionar", 4);
				juego->Confirmar();
			}
			else if (e->KeyCode == Keys::Escape && primeraVez) juego->Cancelar();
			return;
		}

		// en los menus las flechas eligen opciones (con repeticion al mantener la tecla)
		if (HayMenu()) {
			switch (e->KeyCode) {
			case Keys::Up: case Keys::W: NavegarMenu(0, -1); return;
			case Keys::Down: case Keys::S: NavegarMenu(0, 1); return;
			case Keys::Left: case Keys::A: if (primeraVez) NavegarMenu(-1, 0); return;
			case Keys::Right: case Keys::D: if (primeraVez) NavegarMenu(1, 0); return;
			case Keys::Enter: case Keys::Space:
				if (primeraVez) {
					sonido->Interfaz(L"seleccionar", 4);
					juego->Confirmar();
				}
				return;
			default: break;
			}
		}

		switch (e->KeyCode) {
		case Keys::Up: case Keys::W: Presionar(Direccion::Arriba); break;
		case Keys::Down: case Keys::S: Presionar(Direccion::Abajo); break;
		case Keys::Left: case Keys::A: Presionar(Direccion::Izquierda); break;
		case Keys::Right: case Keys::D: Presionar(Direccion::Derecha); break;
		case Keys::Space: disparando = true; break;
		case Keys::Enter: if (primeraVez) juego->Confirmar(); break;
		case Keys::Escape: if (primeraVez) juego->Cancelar(); break;
		case Keys::P: if (primeraVez) juego->Pausar(); break;
		case Keys::R: if (primeraVez) juego->Reiniciar(); break;
		case Keys::M:
			if (primeraVez) {
				juego->AlternarSonido();
				sonido->Activo = juego->SonidoActivo;
				if (!juego->SonidoActivo) sonido->Detener();
				else sonido->Interfaz(L"seleccionar", 4);
			}
			break;
		default: break;
		}
	}

	private: System::Void Juego_KeyUp(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) {
		retenidas->Remove(e->KeyCode);
		switch (e->KeyCode) {
		case Keys::Up: case Keys::W: Soltar(Direccion::Arriba); break;
		case Keys::Down: case Keys::S: Soltar(Direccion::Abajo); break;
		case Keys::Left: case Keys::A: Soltar(Direccion::Izquierda); break;
		case Keys::Right: case Keys::D: Soltar(Direccion::Derecha); break;
		case Keys::Space: disparando = false; break;
		default: break;
		}
	}

	// si la ventana pierde el foco se sueltan las teclas y se pausa (evita tanques "pegados")
	private: System::Void Juego_Deactivate(System::Object^ sender, System::EventArgs^ e) {
		teclas->Clear();
		retenidas->Clear();
		disparando = false;
		if (juego != nullptr && juego->Fase == FasePartida::Jugando) juego->Pausar();
	}

	private: void AlternarPantallaCompleta() {
		pantallaCompleta = !pantallaCompleta;
		if (pantallaCompleta) {
			this->WindowState = FormWindowState::Normal;
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
			this->WindowState = FormWindowState::Maximized;
		}
		else {
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
			this->WindowState = FormWindowState::Normal;
		}
		this->Invalidate();
	}

	// ======================================================================
	//  Utilidades de dibujo
	// ======================================================================
	private: SolidBrush^ Pincel(Color c) {
		int clave = c.ToArgb();
		SolidBrush^ b;
		if (!pinceles->TryGetValue(clave, b)) {
			b = gcnew SolidBrush(c);
			pinceles->Add(clave, b);
		}
		return b;
	}

	private: SolidBrush^ Pincel(int alfa, Color c) {
		return Pincel(Color::FromArgb(alfa, c));
	}

	private: ImageAttributes^ CrearTinte(float r, float v, float a, float opacidad) {
		array<array<float>^>^ m = gcnew array<array<float>^>(5);
		m[0] = gcnew array<float>{ r, 0.0f, 0.0f, 0.0f, 0.0f };
		m[1] = gcnew array<float>{ 0.0f, v, 0.0f, 0.0f, 0.0f };
		m[2] = gcnew array<float>{ 0.0f, 0.0f, a, 0.0f, 0.0f };
		m[3] = gcnew array<float>{ 0.0f, 0.0f, 0.0f, opacidad, 0.0f };
		m[4] = gcnew array<float>{ 0.0f, 0.0f, 0.0f, 0.0f, 1.0f };
		ImageAttributes^ ia = gcnew ImageAttributes();
		ia->SetColorMatrix(gcnew ColorMatrix(m));
		return ia;
	}

	private: void DibujarSprite(Graphics^ g, Bitmap^ atlas, int col, int fila, int x, int y, int tam) {
		g->DrawImage(atlas, System::Drawing::Rectangle(x, y, tam, tam), col * 64, fila * 64, 64, 64, GraphicsUnit::Pixel);
	}

	private: void DibujarSprite(Graphics^ g, Bitmap^ atlas, int col, int fila, int x, int y, int tam, ImageAttributes^ tinte) {
		if (tinte == nullptr) {
			DibujarSprite(g, atlas, col, fila, x, y, tam);
			return;
		}
		g->DrawImage(atlas, System::Drawing::Rectangle(x, y, tam, tam), col * 64, fila * 64, 64, 64, GraphicsUnit::Pixel, tinte);
	}

	private: GraphicsPath^ Redondeado(RectangleF r, float radio) {
		GraphicsPath^ p = gcnew GraphicsPath();
		float d = radio * 2.0f;
		p->AddArc(r.X, r.Y, d, d, 180.0f, 90.0f);
		p->AddArc(r.Right - d, r.Y, d, d, 270.0f, 90.0f);
		p->AddArc(r.Right - d, r.Bottom - d, d, d, 0.0f, 90.0f);
		p->AddArc(r.X, r.Bottom - d, d, d, 90.0f, 90.0f);
		p->CloseFigure();
		return p;
	}

	private: void Tarjeta(Graphics^ g, RectangleF r, Color borde) {
		GraphicsPath^ p = Redondeado(r, 10.0f);
		g->FillPath(Pincel(240, CPanel), p);
		Pen^ lapiz = gcnew Pen(borde, 2.0f);
		g->DrawPath(lapiz, p);
		delete lapiz;
		delete p;
	}

	private: void Oscurecer(Graphics^ g, int alfa, float x, float y, float ancho, float alto) {
		g->FillRectangle(Pincel(alfa, Color::Black), x, y, ancho, alto);
	}

	private: void Texto(Graphics^ g, String^ s, System::Drawing::Font^ f, Color c, float x, float y) {
		g->DrawString(s, f, Pincel(c), x, y);
	}

	private: void TextoCentrado(Graphics^ g, String^ s, System::Drawing::Font^ f, Color c, float cx, float cy) {
		RectangleF zona = RectangleF(cx - 380.0f, cy - 60.0f, 760.0f, 120.0f);
		RectangleF sombra = zona;
		sombra.Offset(2.0f, 2.0f);
		g->DrawString(s, f, Pincel(160, Color::Black), sombra, centro);
		g->DrawString(s, f, Pincel(c), zona, centro);
	}

	private: void TextoDerecha(Graphics^ g, String^ s, System::Drawing::Font^ f, Color c, float xDerecha, float y) {
		g->DrawString(s, f, Pincel(c), RectangleF(xDerecha - 300.0f, y, 300.0f, 40.0f), derecha);
	}

	/// Tecla dibujada como "keycap"
	private: float Tecla(Graphics^ g, String^ s, float x, float y) {
		SizeF tam = g->MeasureString(s, fuenteChica);
		float ancho = Math::Max(26.0f, tam.Width + 12.0f);
		RectangleF r = RectangleF(x, y, ancho, 24.0f);
		GraphicsPath^ p = Redondeado(r, 5.0f);
		g->FillPath(Pincel(CPanelClaro), p);
		Pen^ lapiz = gcnew Pen(CBorde, 1.5f);
		g->DrawPath(lapiz, p);
		delete lapiz;
		delete p;
		g->DrawString(s, fuenteChica, Pincel(CTexto), r, centro);
		return ancho;
	}

	/// Titulo grande con contorno y degradado
	private: void TituloGrande(Graphics^ g, String^ s, float cx, float y, float tam, Color arriba, Color abajo) {
		GraphicsPath^ p = gcnew GraphicsPath();
		StringFormat^ sf = gcnew StringFormat();
		sf->Alignment = StringAlignment::Center;
		p->AddString(s, fuenteTitulo, static_cast<int>(FontStyle::Bold), tam, PointF(cx, y), sf);
		RectangleF limites = p->GetBounds();
		limites.Inflate(1.0f, 1.0f);

		Matrix^ desplazar = gcnew Matrix();
		desplazar->Translate(4.0f, 4.0f);
		GraphicsPath^ sombra = safe_cast<GraphicsPath^>(p->Clone());
		sombra->Transform(desplazar);
		g->FillPath(Pincel(180, Color::Black), sombra);

		LinearGradientBrush^ degradado = gcnew LinearGradientBrush(limites, arriba, abajo, LinearGradientMode::Vertical);
		Pen^ contorno = gcnew Pen(Color::FromArgb(40, 20, 0), 5.0f);
		contorno->LineJoin = LineJoin::Round;
		g->DrawPath(contorno, p);
		g->FillPath(degradado, p);

		delete degradado;
		delete contorno;
		delete desplazar;
		delete sombra;
		delete sf;
		delete p;
	}

	private: bool Parpadeo(int periodo) {
		return (reloj / periodo) % 2 == 0;
	}

	// ======================================================================
	//  Dibujo del mundo
	// ======================================================================
	private: void DibujarExplosion(Graphics^ g, int cx, int cy, int cuadro, int tam) {
		if (cuadro > 2) cuadro = 2;
		if (cuadro < 0) cuadro = 0;
		DibujarSprite(g, imgExplosion, cuadro, 0, cx - tam / 2, cy - tam / 2, tam);
	}

	private: ImageAttributes^ TinteEnemigo(Enemigo^ e) {
		if (e->Tipo == TipoEnemigo::Rapido) return tinteRapido;
		if (e->Tipo == TipoEnemigo::Pesado) {
			if (e->Resistencia >= 3) return tintePesado3;
			if (e->Resistencia == 2) return tintePesado2;
			return tintePesado1;
		}
		return nullptr;
	}

	private: void DibujarTanque(Graphics^ g, Tanque^ t, int fila, ImageAttributes^ tinte) {
		if (t->Estado == EstadoTanque::Explotando) {
			DibujarExplosion(g, t->X + t->Ancho / 2, t->Y + t->Alto / 2, t->FrameExplosion / Config::TicksExplosion, 64);
			return;
		}
		if (t->Estado != EstadoTanque::Vivo) return;
		DibujarSprite(g, imgTanques, static_cast<int>(t->Dir), fila, t->X, t->Y, t->Ancho, tinte);
		// barra de resistencia sobre los tanques pesados (3 impactos)
		Enemigo^ en = dynamic_cast<Enemigo^>(t);
		if (en != nullptr && en->Tipo == TipoEnemigo::Pesado) {
			for (int i = 0; i < 3; i++) {
				Color c = (i < en->Resistencia) ? CVerde : CPanelClaro;
				g->FillRectangle(Pincel(c), t->X + 5 + i * 10, t->Y - 7, 8, 4);
			}
		}
		if (t->TicksEscudo > 0) {
			Pen^ escudo = gcnew Pen(Color::FromArgb(Parpadeo(3) ? 230 : 120, CCian), 2.5f);
			g->DrawEllipse(escudo, t->X - 3, t->Y - 3, t->Ancho + 6, t->Alto + 6);
			delete escudo;
		}
	}

	private: void DibujarNacimiento(Graphics^ g, Enemigo^ e) {
		// estrella que parpadea y cambia de tamano mientras el enemigo aparece
		int fase = (e->TicksNacimiento / 4) % 4;
		int tam = 22 + fase * 6;
		int cx = e->X + e->Ancho / 2;
		int cy = e->Y + e->Alto / 2;
		DibujarSprite(g, imgPowerUps, 3, 0, cx - tam / 2, cy - tam / 2, tam);
	}

	private: void DibujarMapa(Graphics^ g, Mapa^ mapa) {
		int celda = Config::Celda;
		g->FillRectangle(Pincel(Color::FromArgb(8, 8, 10)), 0, 0, mapa->AnchoPx, mapa->AltoPx);

		// cuadricula muy sutil: ayuda a leer el espacio sin distraer
		Pen^ rejilla = gcnew Pen(Color::FromArgb(14, 255, 255, 255), 1.0f);
		for (int i = 1; i < mapa->Columnas; i++) g->DrawLine(rejilla, i * celda, 0, i * celda, mapa->AltoPx);
		for (int i = 1; i < mapa->Filas; i++) g->DrawLine(rejilla, 0, i * celda, mapa->AnchoPx, i * celda);
		delete rejilla;

		// zona de aparicion de enemigos marcada en la fila 0
		for each (int col in mapa->ColumnasAparicion)
			g->FillRectangle(Pincel(22, CRojo), col * celda, 0, celda, celda);

		// bloques (el arbusto se dibuja al final, por encima de los tanques)
		for each (Bloque^ b in mapa->Bloques) {
			if (b->Tipo == TipoBloque::Ladrillo) {
				DibujarSprite(g, imgBloques, 0, 0, b->X, b->Y, celda);
				if (b->Resistencia == 1) g->FillRectangle(Pincel(110, Color::Black), b->X, b->Y, celda, celda);   // ladrillo danado
			}
			else if (b->Tipo == TipoBloque::Acero) {
				DibujarSprite(g, imgBloques, 1, 0, b->X, b->Y, celda);
			}
			else if (b->Tipo == TipoBloque::Agua) {
				DibujarSprite(g, imgBloques, 2 + (reloj / 15) % 2, 0, b->X, b->Y, celda);
			}
			else if (b->Tipo == TipoBloque::Base) {
				if (b->Activo) {
					// halo dorado que indica "protege esto"
					int halo = 40 + (int)(30 * Math::Sin(reloj / 8.0));
					g->FillEllipse(Pincel(halo, CDorado), b->X - 6, b->Y - 6, celda + 12, celda + 12);
					g->DrawImage(imgBase, System::Drawing::Rectangle(b->X, b->Y, celda, celda));
				}
				else DibujarExplosion(g, b->X + celda / 2, b->Y + celda / 2, b->Duracion / Config::TicksExplosion, 72);
			}
		}

		// power-ups (flotan y parpadean cuando estan por desaparecer)
		for each (PowerUp^ p in mapa->PowerUps) {
			if (!p->Activo) continue;
			if (p->Duracion < 90 && (p->Duracion / 5) % 2 == 0) continue;
			int icono = 0;                                          // Resistencia: casco
			if (p->Efecto == TipoPowerUp::Velocidad) icono = 1;     // Velocidad: reloj
			else if (p->Efecto == TipoPowerUp::Disparo) icono = 6;  // Disparo: pistola
			int flota = (int)(3 * Math::Sin(reloj / 5.0));
			g->FillEllipse(Pincel(50, CCian), p->X - 4, p->Y - 4 + flota, celda + 8, celda + 8);
			DibujarSprite(g, imgPowerUps, icono, 0, p->X, p->Y + flota, celda);
		}

		// tanques
		DibujarTanque(g, mapa->TanqueJugador, 0, nullptr);
		for each (Enemigo^ e in mapa->Enemigos) {
			if (e->Estado == EstadoTanque::Vivo && e->TicksNacimiento > 0) {
				DibujarNacimiento(g, e);
				continue;
			}
			int fila = 1;
			if (e->Tipo == TipoEnemigo::Rapido) fila = 2;
			else if (e->Tipo == TipoEnemigo::Pesado) fila = 3;
			DibujarTanque(g, e, fila, TinteEnemigo(e));
		}

		// proyectiles con un pequeno brillo
		for each (Proyectil^ p in mapa->Proyectiles) {
			if (!p->Activo) continue;
			Color c = p->DeJugador ? CDorado : Color::WhiteSmoke;
			g->FillEllipse(Pincel(70, c), p->X - 4, p->Y - 4, p->Ancho + 8, p->Alto + 8);
			g->FillEllipse(Pincel(c), p->X, p->Y, p->Ancho, p->Alto);
		}

		// arbustos por encima de todo
		for each (Bloque^ b in mapa->Bloques) {
			if (b->Tipo == TipoBloque::Arbusto) DibujarSprite(g, imgBloques, 4, 0, b->X, b->Y, celda);
		}

		// efectos (Observer)
		efectos->Dibujar(g);
	}

	/// Mapa + temblor + destellos, recortado a su zona
	private: void DibujarMundo(Graphics^ g) {
		Mapa^ mapa = juego->MapaActual;
		GraphicsState^ guardado = g->Save();
		g->SetClip(RectangleF(0.0f, 0.0f, (float)AnchoMapa, (float)AltoLienzo));
		g->TranslateTransform(efectos->TemblorX, efectos->TemblorY);
		DibujarMapa(g, mapa);
		g->Restore(guardado);

		if (efectos->Destello > 0)
			g->FillRectangle(Pincel(Math::Min(150, efectos->Destello * 8), CRojo), 0, 0, AnchoMapa, AltoLienzo);
		if (efectos->DestelloBueno > 0)
			g->FillRectangle(Pincel(efectos->DestelloBueno * 6, CCian), 0, 0, AnchoMapa, AltoLienzo);

		// alerta: un enemigo esta muy cerca de la base
		if (juego->Fase == FasePartida::Jugando && BaseEnPeligro(mapa)) {
			int alfa = 90 + (int)(80.0 * Math::Sin(reloj / 3.0));
			Pen^ borde = gcnew Pen(Color::FromArgb(alfa, CRojo), 6.0f);
			g->DrawRectangle(borde, 3, 3, AnchoMapa - 6, AltoLienzo - 6);
			delete borde;
			if (Parpadeo(10)) TextoCentrado(g, L"¡LA BASE ESTÁ EN PELIGRO!", fuenteNormal, CRojo, AnchoMapa / 2.0f, 26.0f);
		}
		DibujarConsejo(g);
	}

	private: bool BaseEnPeligro(Mapa^ mapa) {
		Bloque^ b = mapa->Base;
		if (b == nullptr || !b->Activo) return false;
		int limite = Config::Celda * 3;
		for each (Enemigo^ e in mapa->Enemigos) {
			if (e->Estado != EstadoTanque::Vivo || e->TicksNacimiento > 0) continue;
			if (Math::Abs(e->X - b->X) < limite && Math::Abs(e->Y - b->Y) < limite) return true;
		}
		return false;
	}

	/// Consejos del tutorial durante los primeros segundos del nivel 1
	private: void DibujarConsejo(Graphics^ g) {
		if (juego->Fase != FasePartida::Jugando || juego->Partida->Nivel != 1) return;
		int duracion = 140;
		int indice = ticksJugando / duracion;
		if (indice > 3) return;
		String^ consejo = L"Muévete con WASD o las flechas y dispara con ESPACIO";
		if (indice == 1) consejo = L"Rompe los ladrillos para abrir camino; el acero no se rompe";
		else if (indice == 2) consejo = L"Destruye enemigos seguidos para hacer COMBOS y sumar más puntos";
		else if (indice == 3) consejo = L"Recoge los íconos: velocidad, escudo y doble disparo";

		int t = ticksJugando % duracion;
		int alfa = 235;
		if (t < 10) alfa = t * 23;
		else if (t > duracion - 10) alfa = (duracion - t) * 23;
		RectangleF r = RectangleF(20.0f, 46.0f, (float)AnchoMapa - 40.0f, 30.0f);
		GraphicsPath^ p = Redondeado(r, 8.0f);
		g->FillPath(Pincel(alfa * 200 / 255, CPanel), p);
		Pen^ lapiz = gcnew Pen(Color::FromArgb(alfa, CCian), 1.5f);
		g->DrawPath(lapiz, p);
		delete lapiz;
		delete p;
		g->DrawString(String::Format(L"CONSEJO {0}/4 · {1}", indice + 1, consejo), fuenteMini, Pincel(alfa, CTexto), r, centro);
	}

	// ======================================================================
	//  HUD (panel lateral)
	// ======================================================================
	private: void Seccion(Graphics^ g, String^ titulo, float y) {
		float x = (float)AnchoMapa + 18.0f;
		Texto(g, titulo, fuenteMini, CApagado, x, y);
		g->FillRectangle(Pincel(CBorde), x, y + 15.0f, (float)(AnchoLienzo - AnchoMapa) - 36.0f, 1.0f);
	}

	private: void DibujarBarra(Graphics^ g, float x, float y, float ancho, float alto, float fraccion, Color c) {
		if (fraccion < 0.0f) fraccion = 0.0f;
		if (fraccion > 1.0f) fraccion = 1.0f;
		g->FillRectangle(Pincel(CPanelClaro), x, y, ancho, alto);
		g->FillRectangle(Pincel(c), x, y, ancho * fraccion, alto);
	}

	private: float DibujarEfectoActivo(Graphics^ g, int icono, String^ nombre, int ticks, Color c, float y) {
		if (ticks <= 0) return y;
		float x = (float)AnchoMapa + 18.0f;
		DibujarSprite(g, imgPowerUps, icono, 0, (int)x, (int)y, 26);
		Texto(g, nombre, fuenteChica, c, x + 34.0f, y);
		DibujarBarra(g, x + 34.0f, y + 17.0f, 150.0f, 6.0f, (float)ticks / Config::DuracionEfecto, c);
		return y + 34.0f;
	}

	private: void DibujarPanel(Graphics^ g) {
		Mapa^ mapa = juego->MapaActual;
		EstadoJuego^ estado = juego->Partida;
		float x0 = (float)AnchoMapa;
		float x = x0 + 18.0f;
		float anchoPanel = (float)(AnchoLienzo - AnchoMapa);

		g->FillRectangle(Pincel(CPanel), x0, 0.0f, anchoPanel, (float)AltoLienzo);
		g->FillRectangle(Pincel(CBorde), x0, 0.0f, 2.0f, (float)AltoLienzo);

		// encabezado
		Texto(g, L"BATTLE CITY", fuenteNormal, CDorado, x, 14.0f);
		DibujarSprite(g, imgTanques, 3, 0, (int)(x0 + anchoPanel - 46.0f), 10, 28);

		// nivel con indicadores de progreso
		Seccion(g, String::Format(L"NIVEL  ·  {0}", FachadaJuego::NombreDificultad(estado->Dificultad)), 48.0f);
		Texto(g, String::Format(L"{0} / {1}", estado->Nivel, juego->NivelesTotal), fuenteDato, CTexto, x, 66.0f);
		for (int i = 1; i <= juego->NivelesTotal; i++) {
			Color c = i < estado->Nivel ? CVerde : (i == estado->Nivel ? CDorado : CPanelClaro);
			g->FillEllipse(Pincel(c), x0 + anchoPanel - 30.0f - (juego->NivelesTotal - i) * 18.0f, 76.0f, 11.0f, 11.0f);
		}

		// puntaje y record
		Seccion(g, L"PUNTOS", 106.0f);
		Texto(g, String::Format(L"{0:N0}", estado->Puntuacion), fuenteDato, CTexto, x, 124.0f);
		bool superado = estado->Puntuacion > 0 && estado->Puntuacion >= juego->Mejor;
		TextoDerecha(g, String::Format(L"RÉCORD {0:N0}", juego->Mejor), fuenteMini, superado ? CDorado : CApagado,
			x0 + anchoPanel - 18.0f, 134.0f);
		if (estado->Combo >= 2 && estado->TicksCombo > 0) {
			Texto(g, String::Format(L"COMBO x{0}", estado->Combo), fuenteChica, CMagenta, x, 150.0f);
			DibujarBarra(g, x + 96.0f, 155.0f, anchoPanel - 132.0f, 4.0f, (float)estado->TicksCombo / Config::TicksCombo, CMagenta);
		}

		// enemigos restantes como iconos
		int restantes = juego->EnemigosRestantes;
		Seccion(g, String::Format(L"ENEMIGOS RESTANTES: {0}", restantes), 166.0f);
		for (int i = 0; i < restantes; i++) {
			int col = i % 10, fila = i / 10;
			DibujarSprite(g, imgTanques, 0, 1, (int)x + col * 20, 188 + fila * 20, 18, tinteGris);
		}

		// vidas
		Seccion(g, L"VIDAS", 238.0f);
		int vidas = Math::Max(0, mapa->TanqueJugador->Vidas);
		for (int i = 0; i < vidas; i++)
			DibujarSprite(g, imgTanques, 0, 0, (int)x + i * 32, 258, 28);
		if (vidas == 1 && Parpadeo(8))
			Texto(g, L"¡ÚLTIMA VIDA!", fuenteChica, CRojo, x + 40.0f, 264.0f);

		// potenciadores activos con tiempo restante
		Seccion(g, L"POTENCIADORES", 300.0f);
		Jugador^ j = mapa->TanqueJugador;
		float y = 322.0f;
		float inicio = y;
		y = DibujarEfectoActivo(g, 1, L"Velocidad", j->TicksVelocidad, CVerde, y);
		y = DibujarEfectoActivo(g, 0, L"Escudo", j->TicksEscudo, CCian, y);
		y = DibujarEfectoActivo(g, 6, L"Doble disparo", j->TicksDisparo, CDorado, y);
		if (y == inicio) {
			Texto(g, L"Recoge los íconos que", fuenteMini, CApagado, x, y);
			Texto(g, L"aparecen en el mapa", fuenteMini, CApagado, x, y + 14.0f);
		}

		// ayuda de controles siempre visible
		Seccion(g, L"CONTROLES", 432.0f);
		float tx = x;
		tx += Tecla(g, L"WASD", tx, 452.0f) + 6.0f;
		Texto(g, L"mover", fuenteMini, CApagado, tx, 457.0f);
		tx = x + 112.0f;
		tx += Tecla(g, L"P", tx, 452.0f) + 6.0f;
		Texto(g, L"pausa", fuenteMini, CApagado, tx, 457.0f);
		tx = x;
		tx += Tecla(g, L"ESPACIO", tx, 482.0f) + 6.0f;
		Texto(g, L"disparar", fuenteMini, CApagado, tx, 487.0f);
		tx = x + 112.0f;
		tx += Tecla(g, L"M", tx, 482.0f) + 6.0f;
		if (juego->SonidoActivo) Texto(g, L"sonido", fuenteMini, CApagado, tx, 487.0f);
		else Texto(g, L"mudo", fuenteMini, CRojo, tx, 487.0f);
	}

	// ======================================================================
	//  Pantallas (una por cada estado del patron State)
	// ======================================================================
	/// Lista de opciones del estado actual con el tanque del jugador como cursor
	private: void DibujarOpciones(Graphics^ g, float cx, float y0, float paso, System::Drawing::Font^ f) {
		int n = juego->CantidadOpciones;
		for (int i = 0; i < n; i++) {
			String^ s = juego->TextoOpcion(i);
			float cy = y0 + i * paso;
			if (i != juego->Seleccion) {
				TextoCentrado(g, s, f, CApagado, cx, cy);
				continue;
			}
			SizeF tam = g->MeasureString(s, f);
			float ancho = tam.Width + 90.0f;
			RectangleF barra = RectangleF(cx - ancho / 2.0f, cy - paso / 2.0f + 2.0f, ancho, paso - 4.0f);
			GraphicsPath^ p = Redondeado(barra, 6.0f);
			g->FillPath(Pincel(45, CDorado), p);
			delete p;
			int lado = (int)paso - 8;
			if (lado > 26) lado = 26;
			int vaiven = (int)(3.0 * Math::Sin(reloj / 3.0));
			DibujarSprite(g, imgTanques, 3, 0, (int)(cx - tam.Width / 2.0f) - lado - 10 + vaiven, (int)(cy - lado / 2.0f), lado);
			TextoCentrado(g, s, f, CDorado, cx, cy);
		}
	}

	private: String^ DescripcionDificultad() {
		NivelDificultad d = juego->DificultadElegida;
		if (d == NivelDificultad::Facil) return L"Fácil: 5 vidas, menos enemigos y como máximo 3 a la vez";
		if (d == NivelDificultad::Dificil) return L"Difícil: 2 vidas, más enemigos y hasta 5 a la vez";
		return L"Normal: 3 vidas, la experiencia clásica";
	}

	private: void DibujarMenu(Graphics^ g) {
		float cx = AnchoLienzo / 2.0f;

		// fondo: el nivel 1 oscurecido, centrado
		GraphicsState^ guardado = g->Save();
		g->TranslateTransform((AnchoLienzo - AnchoMapa) / 2.0f, 0.0f);
		DibujarMapa(g, juego->MapaActual);
		g->Restore(guardado);
		Oscurecer(g, 210, 0, 0, (float)AnchoLienzo, (float)AltoLienzo);

		// titulo
		TituloGrande(g, L"BATTLE CITY", cx, 8.0f, 64.0f, Color::FromArgb(255, 230, 120), Color::FromArgb(230, 120, 20));
		TextoCentrado(g, L"D E F I E N D E   L A   B A S E", fuenteChica, CCian, cx, 92.0f);

		// desfile de tanques: el jugador perseguido por los tres tipos de enemigo
		int recorrido = (reloj * 3) % (AnchoLienzo + 260) - 60;
		DibujarSprite(g, imgTanques, 3, 0, recorrido, 106, 26);
		DibujarSprite(g, imgTanques, 3, 1, recorrido - 100, 106, 26);
		DibujarSprite(g, imgTanques, 3, 2, recorrido - 140, 106, 26, tinteRapido);
		DibujarSprite(g, imgTanques, 3, 3, recorrido - 180, 106, 26, tintePesado3);

		// menu principal (opciones definidas por EstadoMenu)
		DibujarOpciones(g, cx, 162.0f, 30.0f, fuenteNormal);
		if (juego->Seleccion == 1) TextoCentrado(g, DescripcionDificultad(), fuenteMini, CCian, cx, 245.0f);
		else TextoCentrado(g, L"↑↓ elegir     ←→ cambiar     ENTER aceptar", fuenteMini, CApagado, cx, 245.0f);

		// tarjeta: como jugar
		RectangleF izq = RectangleF(40.0f, 262.0f, 330.0f, 222.0f);
		Tarjeta(g, izq, CBorde);
		Texto(g, L"CÓMO JUGAR", fuenteNormal, CDorado, izq.X + 18.0f, izq.Y + 12.0f);
		float x = izq.X + 18.0f;
		float y = izq.Y + 40.0f;
		float tx = x + Tecla(g, L"WASD", x, y) + 4.0f;
		tx += Tecla(g, L"↑↓←→", tx, y) + 8.0f;
		Texto(g, L"Mover el tanque", fuenteChica, CTexto, tx, y + 4.0f);
		y += 30.0f;
		tx = x + Tecla(g, L"ESPACIO", x, y) + 8.0f;
		Texto(g, L"Disparar", fuenteChica, CTexto, tx, y + 4.0f);
		y += 30.0f;
		tx = x + Tecla(g, L"P", x, y) + 8.0f;
		Texto(g, L"Pausa", fuenteChica, CTexto, tx, y + 4.0f);
		tx += 64.0f;
		tx += Tecla(g, L"M", tx, y) + 8.0f;
		Texto(g, L"Sonido", fuenteChica, CTexto, tx, y + 4.0f);
		y += 30.0f;
		tx = x + Tecla(g, L"F11", x, y) + 8.0f;
		Texto(g, L"Pantalla completa", fuenteChica, CTexto, tx, y + 4.0f);
		y += 32.0f;
		g->DrawImage(imgBase, System::Drawing::Rectangle((int)x, (int)y - 2, 22, 22));
		Texto(g, L"¡Protege el águila!", fuenteChica, CDorado, x + 30.0f, y + 1.0f);
		y += 28.0f;
		DibujarSprite(g, imgTanques, 0, 1, (int)x, (int)y, 22);
		Texto(g, L"Básico", fuenteMini, CTexto, x + 26.0f, y + 5.0f);
		DibujarSprite(g, imgTanques, 0, 2, (int)x + 96, (int)y, 22, tinteRapido);
		Texto(g, L"Cazador", fuenteMini, CTexto, x + 122.0f, y + 5.0f);
		DibujarSprite(g, imgTanques, 0, 3, (int)x + 196, (int)y, 22, tintePesado3);
		Texto(g, L"Pesado ×3", fuenteMini, CTexto, x + 222.0f, y + 5.0f);

		// tarjeta: ranking
		RectangleF der = RectangleF(390.0f, 262.0f, 330.0f, 222.0f);
		Tarjeta(g, der, CBorde);
		g->DrawImage(imgTrofeo, System::Drawing::Rectangle((int)der.X + 16, (int)der.Y + 8, 26, 26));
		Texto(g, L"MEJORES PUNTAJES", fuenteNormal, CDorado, der.X + 48.0f, der.Y + 12.0f);
		List<Puntuacion^>^ ranking = juego->Ranking;
		if (ranking->Count == 0) {
			TextoCentrado(g, L"¡Sé el primero en el ranking!", fuenteChica, CApagado, der.X + der.Width / 2.0f, der.Y + 120.0f);
		}
		for (int i = 0; i < ranking->Count; i++) {
			Puntuacion^ p = ranking[i];
			float fy = der.Y + 44.0f + i * 34.0f;
			Color medalla = i == 0 ? CDorado : (i == 1 ? Color::FromArgb(200, 210, 225) : (i == 2 ? Color::FromArgb(215, 140, 80) : CApagado));
			if (i % 2 == 0) g->FillRectangle(Pincel(CPanelClaro), der.X + 10.0f, fy - 4.0f, der.Width - 20.0f, 30.0f);
			g->FillEllipse(Pincel(medalla), der.X + 20.0f, fy, 22.0f, 22.0f);
			g->DrawString(Convert::ToString(i + 1), fuenteChica, Pincel(CFondo), RectangleF(der.X + 20.0f, fy, 22.0f, 22.0f), centro);
			Texto(g, p->Nombre, fuenteNormal, CTexto, der.X + 54.0f, fy + 1.0f);
			Texto(g, String::Format(L"niv. {0}", p->Nivel), fuenteMini, CApagado, der.X + 120.0f, fy + 5.0f);
			TextoDerecha(g, String::Format(L"{0:N0}", p->Puntos), fuenteNormal, medalla, der.Right - 20.0f, fy + 1.0f);
		}

		TextoCentrado(g, L"Programación Avanzada  ·  Arquitectura en 3 capas  ·  6 patrones de diseño",
			fuenteMini, CApagado, cx, 503.0f);
	}

	private: void DibujarPreparando(Graphics^ g) {
		float cx = AnchoMapa / 2.0f;
		Oscurecer(g, 150, 0, 0, (float)AnchoMapa, (float)AltoLienzo);
		int restante = (Config::TicksPreparacion - juego->TicksFase) * 30 / 1000 + 1;
		if (restante < 1) restante = 1;
		TituloGrande(g, String::Format(L"NIVEL {0}", juego->Partida->Nivel), cx, 150.0f, 56.0f,
			Color::FromArgb(255, 230, 120), Color::FromArgb(230, 120, 20));
		TextoCentrado(g, L"¡PREPÁRATE!", fuenteNormal, CCian, cx, 240.0f);
		// numero de la cuenta regresiva que "late"
		int dentroDelSegundo = (juego->TicksFase * 30) % 1000;
		int alfa = 255 - dentroDelSegundo * 200 / 1000;
		TextoCentrado(g, Convert::ToString(restante), fuenteEnorme, Color::FromArgb(alfa, CTexto), cx, 315.0f);
		TextoCentrado(g, L"ENTER para empezar ya", fuenteMini, CApagado, cx, 400.0f);
	}

	private: void DibujarPausa(Graphics^ g) {
		float cx = AnchoMapa / 2.0f;
		Oscurecer(g, 170, 0, 0, (float)AnchoMapa, (float)AltoLienzo);
		RectangleF r = RectangleF(cx - 170.0f, 140.0f, 340.0f, 236.0f);
		Tarjeta(g, r, CCian);
		TextoCentrado(g, L"PAUSA", fuenteGrande, CTexto, cx, r.Y + 38.0f);
		DibujarOpciones(g, cx, r.Y + 96.0f, 36.0f, fuenteNormal);
		String^ estadoSonido = L"SÍ";
		if (!juego->SonidoActivo) estadoSonido = L"NO";
		TextoCentrado(g, String::Format(L"ESC / P continuar   ·   M sonido: {0}", estadoSonido), fuenteMini, CApagado, cx, r.Bottom - 20.0f);
	}

	private: void FilaResumen(Graphics^ g, RectangleF r, float y, String^ etiqueta, String^ valor, Color c) {
		Texto(g, etiqueta, fuenteChica, CApagado, r.X + 30.0f, y);
		TextoDerecha(g, valor, fuenteNormal, c, r.Right - 30.0f, y - 2.0f);
	}

	private: void DibujarNivelCompletado(Graphics^ g) {
		float cx = AnchoMapa / 2.0f;
		EstadoJuego^ estado = juego->Partida;
		Oscurecer(g, 170, 0, 0, (float)AnchoMapa, (float)AltoLienzo);
		RectangleF r = RectangleF(cx - 190.0f, 96.0f, 380.0f, 322.0f);
		Tarjeta(g, r, CVerde);
		TextoCentrado(g, String::Format(L"¡NIVEL {0} COMPLETADO!", estado->Nivel), fuenteDato, CVerde, cx, r.Y + 36.0f);

		float y = r.Y + 80.0f;
		FilaResumen(g, r, y, L"Enemigos destruidos", Convert::ToString(juego->Estadisticas->Destruidos), CTexto); y += 32.0f;
		FilaResumen(g, r, y, L"Potenciadores", Convert::ToString(juego->Estadisticas->PowerUps), CTexto); y += 32.0f;
		FilaResumen(g, r, y, L"Vidas restantes", Convert::ToString(Math::Max(0, juego->MapaActual->TanqueJugador->Vidas)), CTexto); y += 32.0f;
		FilaResumen(g, r, y, L"Mejor combo", String::Format(L"x{0}", Math::Max(1, estado->MejorCombo)), CMagenta); y += 32.0f;
		FilaResumen(g, r, y, L"Puntos del nivel",
			String::Format(L"+{0:N0}", estado->Puntuacion - estado->PuntosInicioNivel), CDorado); y += 40.0f;

		// barra de "continua automaticamente"
		float fraccion = (float)juego->TicksFase / Config::TicksResumenNivel;
		DibujarBarra(g, r.X + 30.0f, y, r.Width - 60.0f, 4.0f, fraccion, CVerde);
		TextoCentrado(g, L"ENTER para continuar", fuenteChica, CTexto, cx, y + 26.0f);
	}

	private: void DibujarFin(Graphics^ g, bool victoria) {
		float cx = AnchoMapa / 2.0f;
		EstadoJuego^ estado = juego->Partida;
		Color c = victoria ? CDorado : CRojo;
		Oscurecer(g, 185, 0, 0, (float)AnchoMapa, (float)AltoLienzo);
		RectangleF r = RectangleF(cx - 200.0f, 70.0f, 400.0f, 380.0f);
		Tarjeta(g, r, c);

		if (victoria) {
			g->DrawImage(imgTrofeo, System::Drawing::Rectangle((int)cx - 28, (int)r.Y + 14, 56, 56));
			TituloGrande(g, L"¡VICTORIA!", cx, r.Y + 70.0f, 46.0f, Color::FromArgb(255, 240, 150), Color::FromArgb(230, 140, 20));
			TextoCentrado(g, L"Defendiste la base en todos los niveles", fuenteChica, CTexto, cx, r.Y + 140.0f);
		}
		else {
			TituloGrande(g, L"GAME OVER", cx, r.Y + 34.0f, 54.0f, Color::FromArgb(255, 140, 150), Color::FromArgb(200, 30, 50));
			String^ motivo = L"Te quedaste sin vidas";
			if (juego->MapaActual->Base != nullptr && !juego->MapaActual->Base->Activo) motivo = L"La base fue destruida";
			TextoCentrado(g, String::Format(L"{0} en el nivel {1}", motivo, estado->Nivel), fuenteChica, CTexto, cx, r.Y + 120.0f);
		}

		Texto(g, L"PUNTAJE FINAL", fuenteMini, CApagado, cx - 50.0f, r.Y + 162.0f);
		TextoCentrado(g, String::Format(L"{0:N0}", estado->Puntuacion), fuenteGrande, CTexto, cx, r.Y + 198.0f);
		if (juego->EsRecord && Parpadeo(10))
			TextoCentrado(g, L"¡¡ NUEVO RÉCORD !!", fuenteNormal, CDorado, cx, r.Y + 232.0f);

		if (juego->PidiendoIniciales) {
			TextoCentrado(g, L"¡Entraste al TOP 5! Escribe tus iniciales:", fuenteChica, CCian, cx, r.Y + 262.0f);
			String^ ini = juego->Iniciales;
			for (int i = 0; i < 3; i++) {
				RectangleF caja = RectangleF(cx - 75.0f + i * 52.0f, r.Y + 280.0f, 46.0f, 52.0f);
				bool actual = (i == ini->Length);
				GraphicsPath^ p = Redondeado(caja, 6.0f);
				g->FillPath(Pincel(CPanelClaro), p);
				Pen^ lapiz = gcnew Pen(actual ? CCian : CBorde, 2.0f);
				g->DrawPath(lapiz, p);
				delete lapiz;
				delete p;
				String^ letra = String::Empty;
				if (i < ini->Length) letra = ini->Substring(i, 1);
				else if (actual && Parpadeo(8)) letra = L"_";
				g->DrawString(letra, fuenteDato, Pincel(CTexto), caja, centro);
			}
			TextoCentrado(g, L"ENTER guardar  ·  RETROCESO borrar", fuenteMini, CApagado, cx, r.Bottom - 22.0f);
		}
		else {
			DibujarOpciones(g, cx, r.Y + 290.0f, 34.0f, fuenteNormal);
		}
	}

	private: System::Void Juego_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
		Graphics^ g = e->Graphics;
		g->Clear(Color::Black);
		if (juego == nullptr || imgTanques == nullptr) return;

		// el lienzo virtual se escala para llenar la ventana sin deformarse (bandas negras)
		float escala = Math::Min(this->ClientSize.Width / (float)AnchoLienzo, this->ClientSize.Height / (float)AltoLienzo);
		if (escala <= 0.0f) return;
		float ox = (this->ClientSize.Width - AnchoLienzo * escala) / 2.0f;
		float oy = (this->ClientSize.Height - AltoLienzo * escala) / 2.0f;
		g->TranslateTransform(ox, oy);
		g->ScaleTransform(escala, escala);
		g->SetClip(RectangleF(0.0f, 0.0f, (float)AnchoLienzo, (float)AltoLienzo));

		g->InterpolationMode = InterpolationMode::NearestNeighbor;   // pixel art nitido
		g->PixelOffsetMode = PixelOffsetMode::Half;
		g->SmoothingMode = SmoothingMode::AntiAlias;
		g->TextRenderingHint = TextRenderingHint::AntiAlias;
		g->FillRectangle(Pincel(CFondo), 0, 0, AnchoLienzo, AltoLienzo);

		FasePartida fase = juego->Fase;
		if (fase == FasePartida::Menu) {
			DibujarMenu(g);
		}
		else {
			DibujarMundo(g);
			DibujarPanel(g);
			switch (fase) {
			case FasePartida::Preparando: DibujarPreparando(g); break;
			case FasePartida::Pausa: DibujarPausa(g); break;
			case FasePartida::NivelCompletado: DibujarNivelCompletado(g); break;
			case FasePartida::Victoria: DibujarFin(g, true); break;
			case FasePartida::Derrota: DibujarFin(g, false); break;
			default: break;
			}
		}

		// fundido desde negro al cambiar de pantalla
		if (fundido > 0) Oscurecer(g, Math::Min(255, fundido * 25), 0, 0, (float)AnchoLienzo, (float)AltoLienzo);
	}
};
}
