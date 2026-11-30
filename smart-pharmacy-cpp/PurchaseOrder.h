#pragma once
#pragma once
using namespace MySql::Data::MySqlClient;

namespace SmartPharmacyUI {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections::Generic;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class PurchaseOrder : public System::Windows::Forms::Form
	{
	public:
		PurchaseOrder(void)
		{
			InitializeComponent();

			cartTable = gcnew System::Data::DataTable();
			cartTable->Columns->Add("MedicineId", int::typeid);
			cartTable->Columns->Add("Medicine", String::typeid);
			cartTable->Columns->Add("Batch", String::typeid);
			cartTable->Columns->Add("Qty", int::typeid);
			cartTable->Columns->Add("PurchasePrice", double::typeid);
			cartTable->Columns->Add("Expiry", String::typeid);
			cartTable->Columns->Add("GST", double::typeid);
			cartTable->Columns->Add("LineTotal", double::typeid);
			dgvCart->DataSource = cartTable;
			dgvCart->Columns["MedicineId"]->Visible = false;
			dgvCart->Columns["PurchasePrice"]->HeaderText = "Purchase Price";
			dgvCart->Columns["GST"]->HeaderText = "GST %";
			dgvCart->Columns["LineTotal"]->HeaderText = "Line Total";

			LoadSuppliers();
			LoadMedicines();
			UpdateGrandTotal();
		}

	protected:
		~PurchaseOrder()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Data::DataTable^ cartTable;
	private: System::ComponentModel::IContainer^ components;

	private: System::Windows::Forms::Panel^ panelTop;
	private: System::Windows::Forms::Label^ lblTitle;
	private: System::Windows::Forms::Label^ lblSupplier;
	private: System::Windows::Forms::ComboBox^ cmbSupplier;
	private: System::Windows::Forms::Label^ lblMedicine;
	private: System::Windows::Forms::ComboBox^ cmbMedicine;
	private: System::Windows::Forms::Label^ lblBatch;
	private: System::Windows::Forms::TextBox^ txtBatch;
	private: System::Windows::Forms::Label^ lblQty;
	private: System::Windows::Forms::TextBox^ txtQty;
	private: System::Windows::Forms::Label^ lblPrice;
	private: System::Windows::Forms::TextBox^ txtPrice;
	private: System::Windows::Forms::Label^ lblExpiry;
	private: System::Windows::Forms::DateTimePicker^ dtpExpiry;
	private: System::Windows::Forms::Label^ lblGST;
	private: System::Windows::Forms::TextBox^ txtGST;
	private: System::Windows::Forms::Button^ btnAddItem;
	private: System::Windows::Forms::Button^ btnRemoveItem;
	private: System::Windows::Forms::DataGridView^ dgvCart;
	private: System::Windows::Forms::Label^ lblGrandTotal;
	private: System::Windows::Forms::Button^ btnSavePurchase;
	private: System::Windows::Forms::Button^ btnClose;

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->panelTop = (gcnew System::Windows::Forms::Panel());
			   this->lblTitle = (gcnew System::Windows::Forms::Label());
			   this->lblSupplier = (gcnew System::Windows::Forms::Label());
			   this->cmbSupplier = (gcnew System::Windows::Forms::ComboBox());
			   this->lblMedicine = (gcnew System::Windows::Forms::Label());
			   this->cmbMedicine = (gcnew System::Windows::Forms::ComboBox());
			   this->lblBatch = (gcnew System::Windows::Forms::Label());
			   this->txtBatch = (gcnew System::Windows::Forms::TextBox());
			   this->lblQty = (gcnew System::Windows::Forms::Label());
			   this->txtQty = (gcnew System::Windows::Forms::TextBox());
			   this->lblPrice = (gcnew System::Windows::Forms::Label());
			   this->txtPrice = (gcnew System::Windows::Forms::TextBox());
			   this->lblExpiry = (gcnew System::Windows::Forms::Label());
			   this->dtpExpiry = (gcnew System::Windows::Forms::DateTimePicker());
			   this->lblGST = (gcnew System::Windows::Forms::Label());
			   this->txtGST = (gcnew System::Windows::Forms::TextBox());
			   this->btnAddItem = (gcnew System::Windows::Forms::Button());
			   this->btnRemoveItem = (gcnew System::Windows::Forms::Button());
			   this->dgvCart = (gcnew System::Windows::Forms::DataGridView());
			   this->lblGrandTotal = (gcnew System::Windows::Forms::Label());
			   this->btnSavePurchase = (gcnew System::Windows::Forms::Button());
			   this->btnClose = (gcnew System::Windows::Forms::Button());
			   this->panelTop->SuspendLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCart))->BeginInit();
			   this->SuspendLayout();
			   //
			   // panelTop
			   //
			   this->panelTop->BackColor = System::Drawing::Color::FromArgb(25, 42, 71);
			   this->panelTop->Controls->Add(this->lblTitle);
			   this->panelTop->Dock = System::Windows::Forms::DockStyle::Top;
			   this->panelTop->Location = System::Drawing::Point(0, 0);
			   this->panelTop->Name = L"panelTop";
			   this->panelTop->Size = System::Drawing::Size(970, 70);
			   this->panelTop->TabIndex = 0;
			   //
			   // lblTitle
			   //
			   this->lblTitle->AutoSize = true;
			   this->lblTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold));
			   this->lblTitle->ForeColor = System::Drawing::Color::White;
			   this->lblTitle->Location = System::Drawing::Point(25, 18);
			   this->lblTitle->Name = L"lblTitle";
			   this->lblTitle->Size = System::Drawing::Size(280, 32);
			   this->lblTitle->TabIndex = 0;
			   this->lblTitle->Text = L"New Purchase Order";
			   //
			   // lblSupplier
			   //
			   this->lblSupplier->AutoSize = true;
			   this->lblSupplier->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblSupplier->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblSupplier->Location = System::Drawing::Point(25, 85);
			   this->lblSupplier->Name = L"lblSupplier";
			   this->lblSupplier->Size = System::Drawing::Size(60, 18);
			   this->lblSupplier->TabIndex = 1;
			   this->lblSupplier->Text = L"Supplier";
			   //
			   // cmbSupplier
			   //
			   this->cmbSupplier->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			   this->cmbSupplier->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->cmbSupplier->FormattingEnabled = true;
			   this->cmbSupplier->Location = System::Drawing::Point(25, 106);
			   this->cmbSupplier->Name = L"cmbSupplier";
			   this->cmbSupplier->Size = System::Drawing::Size(210, 29);
			   this->cmbSupplier->TabIndex = 2;
			   //
			   // lblMedicine
			   //
			   this->lblMedicine->AutoSize = true;
			   this->lblMedicine->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblMedicine->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblMedicine->Location = System::Drawing::Point(255, 85);
			   this->lblMedicine->Name = L"lblMedicine";
			   this->lblMedicine->Size = System::Drawing::Size(65, 18);
			   this->lblMedicine->TabIndex = 3;
			   this->lblMedicine->Text = L"Medicine";
			   //
			   // cmbMedicine
			   //
			   this->cmbMedicine->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			   this->cmbMedicine->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->cmbMedicine->FormattingEnabled = true;
			   this->cmbMedicine->Location = System::Drawing::Point(255, 106);
			   this->cmbMedicine->Name = L"cmbMedicine";
			   this->cmbMedicine->Size = System::Drawing::Size(210, 29);
			   this->cmbMedicine->TabIndex = 4;
			   //
			   // lblBatch
			   //
			   this->lblBatch->AutoSize = true;
			   this->lblBatch->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblBatch->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblBatch->Location = System::Drawing::Point(485, 85);
			   this->lblBatch->Name = L"lblBatch";
			   this->lblBatch->Size = System::Drawing::Size(85, 18);
			   this->lblBatch->TabIndex = 5;
			   this->lblBatch->Text = L"Batch Number";
			   //
			   // txtBatch
			   //
			   this->txtBatch->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtBatch->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtBatch->Location = System::Drawing::Point(485, 106);
			   this->txtBatch->Name = L"txtBatch";
			   this->txtBatch->Size = System::Drawing::Size(120, 27);
			   this->txtBatch->TabIndex = 6;
			   //
			   // lblQty
			   //
			   this->lblQty->AutoSize = true;
			   this->lblQty->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblQty->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblQty->Location = System::Drawing::Point(620, 85);
			   this->lblQty->Name = L"lblQty";
			   this->lblQty->Size = System::Drawing::Size(55, 18);
			   this->lblQty->TabIndex = 7;
			   this->lblQty->Text = L"Quantity";
			   //
			   // txtQty
			   //
			   this->txtQty->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtQty->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtQty->Location = System::Drawing::Point(620, 106);
			   this->txtQty->Name = L"txtQty";
			   this->txtQty->Size = System::Drawing::Size(80, 27);
			   this->txtQty->TabIndex = 8;
			   //
			   // lblPrice
			   //
			   this->lblPrice->AutoSize = true;
			   this->lblPrice->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblPrice->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblPrice->Location = System::Drawing::Point(715, 85);
			   this->lblPrice->Name = L"lblPrice";
			   this->lblPrice->Size = System::Drawing::Size(95, 18);
			   this->lblPrice->TabIndex = 9;
			   this->lblPrice->Text = L"Purchase Price";
			   //
			   // txtPrice
			   //
			   this->txtPrice->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtPrice->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtPrice->Location = System::Drawing::Point(715, 106);
			   this->txtPrice->Name = L"txtPrice";
			   this->txtPrice->Size = System::Drawing::Size(110, 27);
			   this->txtPrice->TabIndex = 10;
			   //
			   // lblExpiry
			   //
			   this->lblExpiry->AutoSize = true;
			   this->lblExpiry->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblExpiry->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblExpiry->Location = System::Drawing::Point(25, 155);
			   this->lblExpiry->Name = L"lblExpiry";
			   this->lblExpiry->Size = System::Drawing::Size(75, 18);
			   this->lblExpiry->TabIndex = 11;
			   this->lblExpiry->Text = L"Expiry Date";
			   //
			   // dtpExpiry
			   //
			   this->dtpExpiry->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->dtpExpiry->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			   this->dtpExpiry->Location = System::Drawing::Point(25, 176);
			   this->dtpExpiry->MinDate = DateTime::Now;
			   this->dtpExpiry->Value = DateTime::Now.AddYears(1);
			   this->dtpExpiry->Name = L"dtpExpiry";
			   this->dtpExpiry->Size = System::Drawing::Size(210, 27);
			   this->dtpExpiry->TabIndex = 12;
			   //
			   // lblGST
			   //
			   this->lblGST->AutoSize = true;
			   this->lblGST->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblGST->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblGST->Location = System::Drawing::Point(255, 155);
			   this->lblGST->Name = L"lblGST";
			   this->lblGST->Size = System::Drawing::Size(45, 18);
			   this->lblGST->TabIndex = 13;
			   this->lblGST->Text = L"GST %";
			   //
			   // txtGST
			   //
			   this->txtGST->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtGST->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtGST->Location = System::Drawing::Point(255, 176);
			   this->txtGST->Name = L"txtGST";
			   this->txtGST->Size = System::Drawing::Size(100, 27);
			   this->txtGST->TabIndex = 14;
			   //
			   // btnAddItem
			   //
			   this->btnAddItem->BackColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->btnAddItem->FlatAppearance->BorderSize = 0;
			   this->btnAddItem->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->btnAddItem->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnAddItem->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold));
			   this->btnAddItem->ForeColor = System::Drawing::Color::White;
			   this->btnAddItem->Location = System::Drawing::Point(400, 176);
			   this->btnAddItem->Name = L"btnAddItem";
			   this->btnAddItem->Size = System::Drawing::Size(150, 32);
			   this->btnAddItem->TabIndex = 15;
			   this->btnAddItem->Text = L"+ Add to Cart";
			   this->btnAddItem->UseVisualStyleBackColor = false;
			   this->btnAddItem->Click += gcnew System::EventHandler(this, &PurchaseOrder::btnAddItem_Click);
			   //
			   // btnRemoveItem
			   //
			   this->btnRemoveItem->BackColor = System::Drawing::Color::FromArgb(163, 45, 45);
			   this->btnRemoveItem->FlatAppearance->BorderSize = 0;
			   this->btnRemoveItem->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnRemoveItem->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			   this->btnRemoveItem->ForeColor = System::Drawing::Color::White;
			   this->btnRemoveItem->Location = System::Drawing::Point(565, 176);
			   this->btnRemoveItem->Name = L"btnRemoveItem";
			   this->btnRemoveItem->Size = System::Drawing::Size(160, 32);
			   this->btnRemoveItem->TabIndex = 16;
			   this->btnRemoveItem->Text = L"Remove Selected";
			   this->btnRemoveItem->UseVisualStyleBackColor = false;
			   this->btnRemoveItem->Click += gcnew System::EventHandler(this, &PurchaseOrder::btnRemoveItem_Click);
			   //
			   // dgvCart
			   //
			   this->dgvCart->BackgroundColor = System::Drawing::Color::WhiteSmoke;
			   this->dgvCart->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dgvCart->GridColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->dgvCart->Location = System::Drawing::Point(25, 225);
			   this->dgvCart->Name = L"dgvCart";
			   this->dgvCart->ReadOnly = true;
			   this->dgvCart->RowHeadersWidth = 40;
			   this->dgvCart->RowTemplate->Height = 28;
			   this->dgvCart->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dgvCart->Size = System::Drawing::Size(915, 340);
			   this->dgvCart->TabIndex = 17;
			   //
			   // lblGrandTotal
			   //
			   this->lblGrandTotal->AutoSize = true;
			   this->lblGrandTotal->Font = (gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold));
			   this->lblGrandTotal->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblGrandTotal->Location = System::Drawing::Point(25, 585);
			   this->lblGrandTotal->Name = L"lblGrandTotal";
			   this->lblGrandTotal->Size = System::Drawing::Size(230, 29);
			   this->lblGrandTotal->TabIndex = 18;
			   this->lblGrandTotal->Font = gcnew System::Drawing::Font(
				   L"Segoe UI", 22, System::Drawing::FontStyle::Bold
			   );
			   //
			   // btnSavePurchase
			   //
			   this->btnSavePurchase->BackColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->btnSavePurchase->FlatAppearance->BorderSize = 0;
			   this->btnSavePurchase->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->btnSavePurchase->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnSavePurchase->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold));
			   this->btnSavePurchase->ForeColor = System::Drawing::Color::White;
			   this->btnSavePurchase->Location = System::Drawing::Point(635, 575);
			   this->btnSavePurchase->Name = L"btnSavePurchase";
			   this->btnSavePurchase->Size = System::Drawing::Size(160, 45);
			   this->btnSavePurchase->TabIndex = 19;
			   this->btnSavePurchase->Text = L"Save Purchase";
			   this->btnSavePurchase->UseVisualStyleBackColor = false;
			   this->btnSavePurchase->Click += gcnew System::EventHandler(this, &PurchaseOrder::btnSavePurchase_Click);
			   //
			   // btnClose
			   //
			   this->btnClose->BackColor = System::Drawing::Color::FromArgb(120, 120, 120);
			   this->btnClose->FlatAppearance->BorderSize = 0;
			   this->btnClose->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnClose->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12));
			   this->btnClose->ForeColor = System::Drawing::Color::White;
			   this->btnClose->Location = System::Drawing::Point(805, 575);
			   this->btnClose->Name = L"btnClose";
			   this->btnClose->Size = System::Drawing::Size(135, 45);
			   this->btnClose->TabIndex = 20;
			   this->btnClose->Text = L"Close";
			   this->btnClose->UseVisualStyleBackColor = false;
			   this->btnClose->Click += gcnew System::EventHandler(this, &PurchaseOrder::btnClose_Click);
			   //
			   // PurchaseOrder
			   //
			   this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->BackColor = System::Drawing::Color::WhiteSmoke;
			   this->ClientSize = System::Drawing::Size(970, 650);
			   this->Controls->Add(this->dgvCart);
			   this->Controls->Add(this->lblSupplier);
			   this->Controls->Add(this->cmbSupplier);
			   this->Controls->Add(this->lblMedicine);
			   this->Controls->Add(this->cmbMedicine);
			   this->Controls->Add(this->lblBatch);
			   this->Controls->Add(this->txtBatch);
			   this->Controls->Add(this->lblQty);
			   this->Controls->Add(this->txtQty);
			   this->Controls->Add(this->lblPrice);
			   this->Controls->Add(this->txtPrice);
			   this->Controls->Add(this->lblExpiry);
			   this->Controls->Add(this->dtpExpiry);
			   this->Controls->Add(this->lblGST);
			   this->Controls->Add(this->txtGST);
			   this->Controls->Add(this->btnAddItem);
			   this->Controls->Add(this->btnRemoveItem);
			   this->Controls->Add(this->lblGrandTotal);
			   this->Controls->Add(this->btnSavePurchase);
			   this->Controls->Add(this->btnClose);
			   this->Controls->Add(this->panelTop);
			   this->Name = L"PurchaseOrder";
			   this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			   this->Text = L"New Purchase Order";
			   this->panelTop->ResumeLayout(false);
			   this->panelTop->PerformLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCart))->EndInit();
			   this->ResumeLayout(false);
			   this->PerformLayout();
		   }
#pragma endregion

	private: void LoadSuppliers() {
		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter(gcnew MySqlCommand("SELECT id, name FROM suppliers ORDER BY name", conn));
			System::Data::DataTable^ dt = gcnew System::Data::DataTable();
			da->Fill(dt);
			cmbSupplier->DataSource = dt;
			cmbSupplier->DisplayMember = "name";
			cmbSupplier->ValueMember = "id";
			cmbSupplier->SelectedIndex = -1;
		}
		catch (Exception^ ex) { MessageBox::Show("Error loading suppliers: " + ex->Message); }
	}

	private: void LoadMedicines() {
		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter(gcnew MySqlCommand("SELECT id, name FROM medicines ORDER BY name", conn));
			System::Data::DataTable^ dt = gcnew System::Data::DataTable();
			da->Fill(dt);
			cmbMedicine->DataSource = dt;
			cmbMedicine->DisplayMember = "name";
			cmbMedicine->ValueMember = "id";
			cmbMedicine->SelectedIndex = -1;
		}
		catch (Exception^ ex) { MessageBox::Show("Error loading medicines: " + ex->Message); }
	}

	private: void UpdateGrandTotal() {
		double total = 0;
		for each (DataRow ^ row in cartTable->Rows) {
			total += Convert::ToDouble(row["LineTotal"]);
		}
		lblGrandTotal->Text = "Grand Total: " + Char(0x20B9) + " " + String::Format("{0:F2}", total);
	}

	private: System::Void btnAddItem_Click(System::Object^ sender, System::EventArgs^ e) {
		if (cmbSupplier->SelectedValue == nullptr) {
			MessageBox::Show("Please select a supplier first.", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (cmbMedicine->SelectedValue == nullptr) {
			MessageBox::Show("Please select a medicine.", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (txtBatch->Text->Trim() == "") {
			MessageBox::Show("Please enter a batch number.", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		int qty;
		if (!int::TryParse(txtQty->Text, qty) || qty <= 0) {
			MessageBox::Show("Enter a valid quantity.", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		double price;
		if (!double::TryParse(txtPrice->Text, price) || price <= 0) {
			MessageBox::Show("Enter a valid purchase price.", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		double gst;
		if (!double::TryParse(txtGST->Text, gst)) { gst = 0; }

		int medId = Convert::ToInt32(cmbMedicine->SelectedValue);
		String^ medName = cmbMedicine->Text;
		double lineTotal = (price * qty) * (1 + (gst / 100.0));

		DataRow^ row = cartTable->NewRow();
		row["MedicineId"] = medId;
		row["Medicine"] = medName;
		row["Batch"] = txtBatch->Text->Trim();
		row["Qty"] = qty;
		row["PurchasePrice"] = price;
		row["Expiry"] = dtpExpiry->Value.ToString("yyyy-MM-dd");
		row["GST"] = gst;
		row["LineTotal"] = lineTotal;
		cartTable->Rows->Add(row);

		UpdateGrandTotal();

		txtBatch->Text = "";
		txtQty->Text = "";
		txtPrice->Text = "";
		txtGST->Text = "";
	}

	private: System::Void btnRemoveItem_Click(System::Object^ sender, System::EventArgs^ e) {
		if (dgvCart->CurrentRow != nullptr) {
			System::Data::DataRowView^ drv = safe_cast<System::Data::DataRowView^>(dgvCart->CurrentRow->DataBoundItem);
			drv->Row->Delete();
			UpdateGrandTotal();
		}
		else {
			MessageBox::Show("Please select a row in the cart first.", "Select Row", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}
	}

	private: System::Void btnSavePurchase_Click(System::Object^ sender, System::EventArgs^ e) {
		if (cartTable->Rows->Count == 0) {
			MessageBox::Show("Please add at least one item to the purchase.", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (cmbSupplier->SelectedValue == nullptr) {
			MessageBox::Show("Please select a supplier.", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			conn->Open();

			double grandTotal = 0, gstTotal = 0;
			for each (DataRow ^ row in cartTable->Rows) {
				double lineTotal = Convert::ToDouble(row["LineTotal"]);
				double baseAmt = Convert::ToDouble(row["PurchasePrice"]) * Convert::ToInt32(row["Qty"]);
				grandTotal += lineTotal;
				gstTotal += (lineTotal - baseAmt);
			}

			int supplierId = Convert::ToInt32(cmbSupplier->SelectedValue);

			MySqlCommand^ cmdPurchase = gcnew MySqlCommand(
				"INSERT INTO purchases (supplier_id, total_amount, gst_amount) VALUES (@sup, @total, @gst)", conn);
			cmdPurchase->Parameters->AddWithValue("@sup", supplierId);
			cmdPurchase->Parameters->AddWithValue("@total", grandTotal);
			cmdPurchase->Parameters->AddWithValue("@gst", gstTotal);
			cmdPurchase->ExecuteNonQuery();

			MySqlCommand^ lastIdCmd = gcnew MySqlCommand("SELECT LAST_INSERT_ID()", conn);
			int purchaseId = Convert::ToInt32(lastIdCmd->ExecuteScalar());

			for each (DataRow ^ row in cartTable->Rows) {
				int medId = Convert::ToInt32(row["MedicineId"]);
				String^ batch = row["Batch"]->ToString();
				int qty = Convert::ToInt32(row["Qty"]);
				double price = Convert::ToDouble(row["PurchasePrice"]);
				String^ expiry = row["Expiry"]->ToString();
				double gst = Convert::ToDouble(row["GST"]);
				double lineTotal = Convert::ToDouble(row["LineTotal"]);

				MySqlCommand^ cmdItem = gcnew MySqlCommand(
					"INSERT INTO purchase_items (purchase_id, medicine_id, batch_number, quantity, purchase_price, expiry_date, gst_percent, line_total) "
					"VALUES (@pid, @mid, @batch, @qty, @price, @exp, @gst, @total)", conn);
				cmdItem->Parameters->AddWithValue("@pid", purchaseId);
				cmdItem->Parameters->AddWithValue("@mid", medId);
				cmdItem->Parameters->AddWithValue("@batch", batch);
				cmdItem->Parameters->AddWithValue("@qty", qty);
				cmdItem->Parameters->AddWithValue("@price", price);
				cmdItem->Parameters->AddWithValue("@exp", expiry);
				cmdItem->Parameters->AddWithValue("@gst", gst);
				cmdItem->Parameters->AddWithValue("@total", lineTotal);
				cmdItem->ExecuteNonQuery();

				MySqlCommand^ cmdBatch = gcnew MySqlCommand(
					"INSERT INTO batches (medicine_id, batch_number, quantity, purchase_price, expiry_date) "
					"VALUES (@mid, @batch, @qty, @price, @exp)", conn);
				cmdBatch->Parameters->AddWithValue("@mid", medId);
				cmdBatch->Parameters->AddWithValue("@batch", batch);
				cmdBatch->Parameters->AddWithValue("@qty", qty);
				cmdBatch->Parameters->AddWithValue("@price", price);
				cmdBatch->Parameters->AddWithValue("@exp", expiry);
				cmdBatch->ExecuteNonQuery();

				MySqlCommand^ cmdUpdateMed = gcnew MySqlCommand(
					"UPDATE medicines SET quantity = quantity + @qty, purchase_price = @price WHERE id = @mid", conn);
				cmdUpdateMed->Parameters->AddWithValue("@qty", qty);
				cmdUpdateMed->Parameters->AddWithValue("@price", price);
				cmdUpdateMed->Parameters->AddWithValue("@mid", medId);
				cmdUpdateMed->ExecuteNonQuery();
			}

			conn->Close();

			MessageBox::Show(
				"Purchase order saved successfully!\nGrand Total: \u20B9" + String::Format("{0:F2}", grandTotal),
				"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);

			cartTable->Rows->Clear();
			UpdateGrandTotal();
		}
		catch (Exception^ ex) {
			MessageBox::Show("Error saving purchase: " + ex->Message, "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
