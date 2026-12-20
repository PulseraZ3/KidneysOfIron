
#pragma once
#include <fstream>

namespace warstrategy {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;
    using namespace System::IO;

    public ref class FrmScores : public Form
    {
    public:
        FrmScores(void)
        {
            InitializeComponent();

            dgvScores->Columns->Add("Jugador", "COMANDANTE");
            dgvScores->Columns->Add("Nivel", "CAMPAÑA");
            dgvScores->Columns->Add("Puntaje", "PUNTUACIÓN");

            EstilizarTabla();
            CargarScores();
        }

        void EstilizarTabla()
        {
            // TABLA
            dgvScores->BackgroundColor = Color::FromArgb(29, 34, 29);
            dgvScores->BorderStyle = BorderStyle::None;
            dgvScores->GridColor = Color::FromArgb(65, 72, 61);
            dgvScores->CellBorderStyle =
                DataGridViewCellBorderStyle::SingleHorizontal;

            // ENCABEZADOS
            dgvScores->EnableHeadersVisualStyles = false;

            dgvScores->ColumnHeadersDefaultCellStyle->BackColor =
                Color::FromArgb(66, 78, 57);

            dgvScores->ColumnHeadersDefaultCellStyle->ForeColor =
                Color::FromArgb(225, 225, 210);

            dgvScores->ColumnHeadersDefaultCellStyle->Font =
                gcnew System::Drawing::Font(
                    L"Segoe UI", 10,
                    System::Drawing::FontStyle::Bold
                );

            dgvScores->ColumnHeadersDefaultCellStyle->Alignment =
                System::Windows::Forms::DataGridViewContentAlignment::MiddleCenter;

            dgvScores->ColumnHeadersHeight = 43;

            // FILAS
            dgvScores->DefaultCellStyle->BackColor =
                Color::FromArgb(38, 43, 38);

            dgvScores->DefaultCellStyle->ForeColor =
                Color::FromArgb(215, 218, 207);

            dgvScores->DefaultCellStyle->Font =
                gcnew System::Drawing::Font(
                    L"Segoe UI", 10,
                    System::Drawing::FontStyle::Regular
                );

            dgvScores->DefaultCellStyle->Alignment =
                System::Windows::Forms::DataGridViewContentAlignment::MiddleCenter;

            dgvScores->DefaultCellStyle->SelectionBackColor =
                Color::FromArgb(82, 94, 67);

            dgvScores->DefaultCellStyle->SelectionForeColor =
                Color::White;

            dgvScores->DefaultCellStyle->Padding =
                System::Windows::Forms::Padding(8, 0, 8, 0);

            // FILAS ALTERNADAS
            dgvScores->AlternatingRowsDefaultCellStyle->BackColor =
                Color::FromArgb(47, 53, 46);

            // CONFIGURACION ADICIONAL
            dgvScores->RowTemplate->Height = 43;
            dgvScores->RowHeadersVisible = false;
            dgvScores->AllowUserToResizeRows = false;

            dgvScores->ColumnHeadersHeightSizeMode =
                System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;

            dgvScores->Columns["Jugador"]->FillWeight = 145;
            dgvScores->Columns["Nivel"]->FillWeight = 85;
            dgvScores->Columns["Puntaje"]->FillWeight = 100;
        }

        void CargarScores()
        {
            String^ ruta = "scores.bin";

            dgvScores->Rows->Clear();

            if (!File::Exists(ruta))
                return;

            try
            {
                BinaryReader^ archivo = gcnew BinaryReader(
                    File::Open(
                        ruta,
                        FileMode::Open,
                        FileAccess::Read
                    )
                );

                try
                {
                    while (archivo->BaseStream->Position <
                        archivo->BaseStream->Length)
                    {
                        String^ jugador = archivo->ReadString();
                        int nivel = archivo->ReadInt32();
                        int puntaje = archivo->ReadInt32();

                        dgvScores->Rows->Add(
                            jugador,
                            nivel,
                            puntaje
                        );
                    }
                }
                finally
                {
                    delete archivo;
                }

                // ORDENAR PUNTUACIONES DE MAYOR A MENOR
                dgvScores->Sort(
                    dgvScores->Columns["Puntaje"],
                    System::ComponentModel::ListSortDirection::Descending
                );

                // RESALTAR PRIMER PUESTO
                if (dgvScores->Rows->Count > 0)
                {
                    DataGridViewRow^ primeraFila = dgvScores->Rows[0];

                    primeraFila->DefaultCellStyle->BackColor =
                        Color::FromArgb(83, 76, 45);

                    primeraFila->DefaultCellStyle->ForeColor =
                        Color::FromArgb(245, 215, 135);

                    primeraFila->DefaultCellStyle->Font =
                        gcnew System::Drawing::Font(
                            L"Segoe UI", 10,
                            System::Drawing::FontStyle::Bold
                        );
                }
            }
            catch (Exception^ e)
            {
                MessageBox::Show(
                    "Error al leer las puntuaciones: " + e->Message,
                    "ERROR DE ARCHIVO",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Error
                );
            }
        }

    protected:
        ~FrmScores()
        {
            if (components != nullptr)
                delete components;
        }

    private:
        System::Windows::Forms::DataGridView^ dgvScores;
        System::Windows::Forms::Button^ btnCerrar;

        System::Windows::Forms::Label^ lblTitulo;
        System::Windows::Forms::Label^ lblSubtitulo;
        System::Windows::Forms::Label^ lblLinea;
        System::Windows::Forms::Label^ lblEstado;

        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code

        void InitializeComponent(void)
        {
            this->components =
                gcnew System::ComponentModel::Container();

            this->dgvScores =
                gcnew System::Windows::Forms::DataGridView();

            this->btnCerrar =
                gcnew System::Windows::Forms::Button();

            this->lblTitulo =
                gcnew System::Windows::Forms::Label();

            this->lblSubtitulo =
                gcnew System::Windows::Forms::Label();

            this->lblLinea =
                gcnew System::Windows::Forms::Label();

            this->lblEstado =
                gcnew System::Windows::Forms::Label();

            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(
                this->dgvScores))->BeginInit();

            this->SuspendLayout();

            // TITULO
            this->lblTitulo->AutoSize = false;
            this->lblTitulo->Location = Point(35, 20);
            this->lblTitulo->Size = System::Drawing::Size(660, 40);
            this->lblTitulo->Text = L"REGISTRO DE OPERACIONES";

            this->lblTitulo->Font =
                gcnew System::Drawing::Font(
                    L"Segoe UI", 19,
                    System::Drawing::FontStyle::Bold
                );

            this->lblTitulo->ForeColor =
                Color::FromArgb(222, 220, 199);

            this->lblTitulo->TextAlign =
                System::Drawing::ContentAlignment::MiddleLeft;

            // SUBTITULO
            this->lblSubtitulo->AutoSize = false;
            this->lblSubtitulo->Location = Point(38, 61);
            this->lblSubtitulo->Size = System::Drawing::Size(650, 23);
            this->lblSubtitulo->Text = L"";

            this->lblSubtitulo->Font =
                gcnew System::Drawing::Font(
                    L"Segoe UI", 8,
                    System::Drawing::FontStyle::Bold
                );

            this->lblSubtitulo->ForeColor =
                Color::FromArgb(145, 153, 129);

            this->lblSubtitulo->TextAlign =
                System::Drawing::ContentAlignment::MiddleLeft;

            // LINEA DECORATIVA
            this->lblLinea->AutoSize = false;
            this->lblLinea->Location = Point(38, 91);
            this->lblLinea->Size = System::Drawing::Size(660, 2);

            this->lblLinea->BackColor =
                Color::FromArgb(105, 119, 79);

            // TABLA
            this->dgvScores->AllowUserToAddRows = false;
            this->dgvScores->AllowUserToDeleteRows = false;
            this->dgvScores->AllowUserToResizeColumns = false;

            this->dgvScores->AutoSizeColumnsMode =
                System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;

            this->dgvScores->Location = Point(38, 110);
            this->dgvScores->Name = L"dgvScores";
            this->dgvScores->ReadOnly = true;
            this->dgvScores->MultiSelect = false;

            this->dgvScores->SelectionMode =
                System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;

            this->dgvScores->Size = System::Drawing::Size(660, 310);
            this->dgvScores->TabIndex = 0;

            // ESTADO
            this->lblEstado->AutoSize = false;
            this->lblEstado->Location = Point(38, 430);
            this->lblEstado->Size = System::Drawing::Size(420, 30);
            this->lblEstado->Text = L"ARCHIVO DE PUNTUACIONES";

            this->lblEstado->Font =
                gcnew System::Drawing::Font(
                    L"Segoe UI", 8,
                    System::Drawing::FontStyle::Bold
                );

            this->lblEstado->ForeColor =
                Color::FromArgb(145, 153, 129);

            this->lblEstado->TextAlign =
                System::Drawing::ContentAlignment::MiddleLeft;

            // BOTON CERRAR
            this->btnCerrar->Location = Point(523, 430);
            this->btnCerrar->Size = System::Drawing::Size(175, 36);
            this->btnCerrar->Text = L"CERRAR REGISTRO";

            this->btnCerrar->Font =
                gcnew System::Drawing::Font(
                    L"Segoe UI", 8.5f,
                    System::Drawing::FontStyle::Bold
                );

            this->btnCerrar->BackColor =
                Color::FromArgb(66, 78, 57);

            this->btnCerrar->ForeColor =
                Color::FromArgb(225, 225, 210);

            this->btnCerrar->FlatStyle =
                System::Windows::Forms::FlatStyle::Flat;

            this->btnCerrar->FlatAppearance->BorderColor =
                Color::FromArgb(105, 119, 79);

            this->btnCerrar->FlatAppearance->BorderSize = 1;

            this->btnCerrar->Cursor =
                System::Windows::Forms::Cursors::Hand;

            this->btnCerrar->UseVisualStyleBackColor = false;

            this->btnCerrar->Click +=
                gcnew System::EventHandler(
                    this,
                    &FrmScores::btnCerrar_Click
                );

            // FORMULARIO
            this->AutoScaleDimensions =
                System::Drawing::SizeF(6, 13);

            this->AutoScaleMode =
                System::Windows::Forms::AutoScaleMode::Font;

            this->BackColor =
                Color::FromArgb(27, 32, 28);

            this->ClientSize =
                System::Drawing::Size(736, 490);

            this->Controls->Add(this->lblTitulo);
            this->Controls->Add(this->lblSubtitulo);
            this->Controls->Add(this->lblLinea);
            this->Controls->Add(this->dgvScores);
            this->Controls->Add(this->lblEstado);
            this->Controls->Add(this->btnCerrar);

            this->FormBorderStyle =
                System::Windows::Forms::FormBorderStyle::FixedSingle;

            this->MaximizeBox = false;

            this->StartPosition =
                System::Windows::Forms::FormStartPosition::CenterParent;

            this->Name = L"FrmScores";
            this->Text = L"WARSTRATEGY - ARCHIVO MILITAR";

            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(
                this->dgvScores))->EndInit();

            this->ResumeLayout(false);
        }

#pragma endregion

    private:
        System::Void btnCerrar_Click(
            System::Object^ sender,
            System::EventArgs^ e)
        {
            this->Close();
        }
    };
}
