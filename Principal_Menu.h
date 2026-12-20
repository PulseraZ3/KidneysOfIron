#pragma once
#include "Elegir_escenario.h"
#include "Creditos.h"
#include "Opciones.h"
#include "FrmScores.h"
#include "audioManager.h"
#include <cstdlib>
#include <ctime>
#include <array>

namespace warstrategy {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Resumen de Principal_Menu
	/// </summary>
	public ref class Principal_Menu : public System::Windows::Forms::Form
	{

	private:

		int numeroActual;

		void CambiarFondoAleatorio() {
			int nuevoNumero = (rand() % 7) + 1;

			while (nuevoNumero == numeroActual) {
				nuevoNumero = (rand() % 7) + 1;
			}
			numeroActual = nuevoNumero;

			String^ ruta = "Assets\\wallPapers\\" + numeroActual.ToString() + ".png";

			if (pictureBox1->Image != nullptr) {
				delete pictureBox1->Image;
			}

			if (System::IO::File::Exists(ruta)) {
				pictureBox1->Image = Image::FromFile(ruta);
			}
		}

	public:
		Principal_Menu(void)
		{
			InitializeComponent();
			srand((unsigned int)time(NULL));
			numeroActual = 0;
			CambiarFondoAleatorio();
			EstilizarBoton(button1);
			EstilizarBoton(button3);
			EstilizarBoton(btnScore);
			EstilizarBoton(button4);
			EstilizarLabel(label1);
			CentrarTitulo();
		}
		void EstilizarLabel(Label^ texto)
		{
			texto->BackColor = Color::FromArgb(35, 43, 36);
			texto->ForeColor = Color::FromArgb(235, 210, 155);

			texto->Font = gcnew Drawing::Font(
				L"Impact",
				38,
				FontStyle::Regular
			);

			texto->Text = L"KIDNEYS OF IRON";
			texto->TextAlign = ContentAlignment::MiddleCenter;

			texto->BorderStyle = BorderStyle::FixedSingle;
			texto->AutoSize = false;

			texto->Size = Drawing::Size(650, 90);
			texto->Anchor = AnchorStyles::Top;
		}
		void CentrarTitulo()
		{
			label1->Left = (this->ClientSize.Width - label1->Width) / 2;
			label1->Top = 65;
		}
		void EstilizarBoton(Button^ boton)
		{
			boton->FlatStyle = FlatStyle::Flat;

			boton->FlatAppearance->BorderSize = 1;
			boton->FlatAppearance->BorderColor =
				Color::FromArgb(180, 150, 90);

			boton->FlatAppearance->MouseOverBackColor =
				Color::FromArgb(75, 85, 65);

			boton->FlatAppearance->MouseDownBackColor =
				Color::FromArgb(100, 85, 55);

			boton->BackColor = Color::FromArgb(35, 43, 36);
			boton->ForeColor = Color::FromArgb(230, 215, 175);

			boton->Font = gcnew Drawing::Font(
				L"Segoe UI Semibold",
				13,
				FontStyle::Bold
			);

			boton->Cursor = Cursors::Hand;
			boton->UseVisualStyleBackColor = false;
		}
	protected:
		~Principal_Menu()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::Button^ button1;

	private: System::Windows::Forms::Button^ button3;
	private: System::Windows::Forms::Button^ button4;
	private: System::Windows::Forms::Button^ btnScore;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::Timer^ timer1;
	private: System::ComponentModel::IContainer^ components;

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->components = (gcnew System::ComponentModel::Container());
			   this->button1 = (gcnew System::Windows::Forms::Button());
			   this->button3 = (gcnew System::Windows::Forms::Button());
			   this->button4 = (gcnew System::Windows::Forms::Button());
			   this->btnScore = (gcnew System::Windows::Forms::Button());
			   this->label1 = (gcnew System::Windows::Forms::Label());
			   this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			   this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			   this->SuspendLayout();
			   // 
			   // button1
			   // 
			   this->button1->Font = (gcnew System::Drawing::Font(L"Modern No. 20", 16.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->button1->Location = System::Drawing::Point(430, 197);
			   this->button1->Margin = System::Windows::Forms::Padding(2);
			   this->button1->Name = L"button1";
			   this->button1->Size = System::Drawing::Size(170, 50);
			   this->button1->TabIndex = 0;
			   this->button1->Text = L"Jugar";
			   this->button1->UseVisualStyleBackColor = true;
			   this->button1->Click += gcnew System::EventHandler(this, &Principal_Menu::button1_Click);
			   // 
			   // button3
			   // 
			   this->button3->Font = (gcnew System::Drawing::Font(L"Modern No. 20", 16.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->button3->Location = System::Drawing::Point(430, 261);
			   this->button3->Margin = System::Windows::Forms::Padding(2);
			   this->button3->Name = L"button3";
			   this->button3->Size = System::Drawing::Size(170, 50);
			   this->button3->TabIndex = 2;
			   this->button3->Text = L"Creditos";
			   this->button3->UseVisualStyleBackColor = true;
			   this->button3->Click += gcnew System::EventHandler(this, &Principal_Menu::button3_Click);
			   // 
			   // button4
			   // 
			   this->button4->Font = (gcnew System::Drawing::Font(L"Modern No. 20", 16.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->button4->Location = System::Drawing::Point(462, 396);
			   this->button4->Margin = System::Windows::Forms::Padding(2);
			   this->button4->Name = L"button4";
			   this->button4->Size = System::Drawing::Size(97, 42);
			   this->button4->TabIndex = 3;
			   this->button4->Text = L"Salir";
			   this->button4->UseVisualStyleBackColor = true;
			   this->button4->Click += gcnew System::EventHandler(this, &Principal_Menu::button4_Click);
			   // 
			   // btnScore
			   // 
			   this->btnScore->Font = (gcnew System::Drawing::Font(L"Modern No. 20", 16.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->btnScore->Location = System::Drawing::Point(430, 323);
			   this->btnScore->Margin = System::Windows::Forms::Padding(2);
			   this->btnScore->Name = L"btnScore";
			   this->btnScore->Size = System::Drawing::Size(170, 50);
			   this->btnScore->TabIndex = 6;
			   this->btnScore->Text = L"Score";
			   this->btnScore->UseVisualStyleBackColor = true;
			   this->btnScore->Click += gcnew System::EventHandler(this, &Principal_Menu::btnScore_Click);
			   // 
			   // label1
			   // 
			   this->label1->AutoSize = true;
			   this->label1->BackColor = System::Drawing::Color::Transparent;
			   this->label1->Font = (gcnew System::Drawing::Font(L"MingLiU_HKSCS-ExtB", 36, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->label1->Location = System::Drawing::Point(321, 79);
			   this->label1->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			   this->label1->Name = L"label1";
			   this->label1->Size = System::Drawing::Size(380, 48);
			   this->label1->TabIndex = 4;
			   this->label1->Text = L"Kidneys of iron";
			   // 
			   // pictureBox1
			   // 
			   this->pictureBox1->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->pictureBox1->Location = System::Drawing::Point(0, 0);
			   this->pictureBox1->Margin = System::Windows::Forms::Padding(2);
			   this->pictureBox1->Name = L"pictureBox1";
			   this->pictureBox1->Size = System::Drawing::Size(1066, 627);
			   this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::StretchImage;
			   this->pictureBox1->TabIndex = 5;
			   this->pictureBox1->TabStop = false;
			   this->pictureBox1->Click += gcnew System::EventHandler(this, &Principal_Menu::pictureBox1_Click);
			   // 
			   // timer1
			   // 
			   this->timer1->Enabled = true;
			   this->timer1->Interval = 10000;
			   this->timer1->Tick += gcnew System::EventHandler(this, &Principal_Menu::timer1_Tick);
			   // 
			   // Principal_Menu
			   // 
			   this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->ClientSize = System::Drawing::Size(1066, 627);
			   this->Controls->Add(this->label1);
			   this->Controls->Add(this->button4);
			   this->Controls->Add(this->btnScore);
			   this->Controls->Add(this->button3);
			   this->Controls->Add(this->button1);
			   this->Controls->Add(this->pictureBox1);
			   this->Name = L"Principal_Menu";
			   this->Text = L"Principal_Menu";
			   this->Load += gcnew System::EventHandler(this, &Principal_Menu::Principal_Menu_Load);
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			   this->ResumeLayout(false);
			   this->PerformLayout();

		   }
#pragma endregion

	private: System::Void Principal_Menu_Load(System::Object^ sender, System::EventArgs^ e) {
		AudioManager::ReproducirMusica(L"Assets/Audio/menu.mp3");
	}
	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
		Elegir_escenario^ jugar = gcnew Elegir_escenario();
		this->Hide();
		jugar->ShowDialog();
		delete jugar;
		this->Show();
	}
	private: System::Void button4_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	private: System::Void button2_Click(System::Object^ sender, System::EventArgs^ e) {
		Opciones^ opc = gcnew Opciones();
		this->Hide();
		opc->ShowDialog();
		delete opc;
		this->Show();
	}
	private: System::Void button3_Click(System::Object^ sender, System::EventArgs^ e) {
		Creditos^ cre = gcnew Creditos();
		this->Hide();
		cre->ShowDialog();
		delete cre;
		this->Show();
	}
	private: System::Void btnScore_Click(System::Object^ sender, System::EventArgs^ e) {
		FrmScores^ ventana = gcnew FrmScores();
		this->Hide();
		ventana->ShowDialog();
		delete ventana;
		this->Show();
	}
	private: System::Void pictureBox1_Click(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void timer1_Tick(System::Object^ sender, System::EventArgs^ e) {
		CambiarFondoAleatorio();
	}
	};
}