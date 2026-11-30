#pragma once
#include "ManageUsers.h"
#include "PurchaseOrder.h"
using namespace MySql::Data::MySqlClient;

namespace SmartPharmacyUI {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Collections::Generic;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class Dashboard : public System::Windows::Forms::Form
	{
	public:
		Dashboard(String^ userRole)
		{
			InitializeComponent();

			this->userRole = userRole;

			LoadDashboardStats();
			ApplyRolePermissions();

			pnlHome->Visible = true;
			pnlHome->BringToFront();
		}

	protected:
		~Dashboard()
		{
			if (components)
			{
				delete components;
			}
		}

	private: bool isDarkMode = false;
	private: String^ userRole;
	private: int editingMedId = -1;

	private: System::Windows::Forms::Button^ button1;
	private: System::Windows::Forms::Button^ button2;
	private: System::Windows::Forms::Button^ button3;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::Panel^ panel2;
	private: System::Windows::Forms::Button^ button4;

		   // ===== Home dashboard =====
	private: System::Windows::Forms::Panel^ pnlHome;
	private: System::Windows::Forms::Panel^ pnlToday;
	private: System::Windows::Forms::Label^ lblTodayTitle;
	private: System::Windows::Forms::Label^ lblTodayValue;
	private: System::Windows::Forms::Panel^ pnlInvoices;
	private: System::Windows::Forms::Label^ lblInvoicesTitle;
	private: System::Windows::Forms::Label^ lblInvoicesValue;
	private: System::Windows::Forms::Panel^ pnlProducts;
	private: System::Windows::Forms::Label^ lblProductsTitle;
	private: System::Windows::Forms::Label^ lblProductsValue;
	private: System::Windows::Forms::Panel^ pnlLowStock;
	private: System::Windows::Forms::Label^ lblLowStockTitle;
	private: System::Windows::Forms::Label^ lblLowStockValue;
	private: System::Windows::Forms::Panel^ pnlExpiring;
	private: System::Windows::Forms::Label^ lblExpiringTitle;
	private: System::Windows::Forms::Label^ lblExpiringValue;
	private: System::Windows::Forms::Panel^ pnlWeekSales;
	private: System::Windows::Forms::Label^ lblWeekTitle;
	private: System::Windows::Forms::Label^ lblWeekValue;
	private: System::Windows::Forms::Panel^ pnlMonthSales;
	private: System::Windows::Forms::Label^ lblMonthTitle;
	private: System::Windows::Forms::Label^ lblMonthValue;
	private: System::Windows::Forms::Panel^ pnlProfit;
	private: System::Windows::Forms::Label^ lblProfitTitle;
	private: System::Windows::Forms::Label^ lblProfitValue;
	private: System::Windows::Forms::Panel^ pnlTopSelling;
	private: System::Windows::Forms::Label^ lblTopSellingTitle;
	private: System::Windows::Forms::DataGridView^ dgvTopSelling;
	private: System::Windows::Forms::Panel^ pnlPayments;
	private: System::Windows::Forms::Label^ lblPaymentsTitle;
	private: System::Windows::Forms::DataGridView^ dgvPayments;

		   // ===== Add Medicine (catalog) =====
	private: System::Windows::Forms::Panel^ pnlAddMedicine;
	private: System::Windows::Forms::Label^ label13;
	private: System::Windows::Forms::Label^ label14;
	private: System::Windows::Forms::Button^ button5;
	private: System::Windows::Forms::Label^ lblMedIDCap;
	private: System::Windows::Forms::TextBox^ txtMedicineID;
	private: System::Windows::Forms::Label^ lblMedNameCap;
	private: System::Windows::Forms::TextBox^ txtMedName;
	private: System::Windows::Forms::Label^ lblGenericNameCap;
	private: System::Windows::Forms::TextBox^ txtGenericName;
	private: System::Windows::Forms::Label^ lblBrandCap;
	private: System::Windows::Forms::TextBox^ txtBrand;
	private: System::Windows::Forms::Label^ lblCategoryCap;
	private: System::Windows::Forms::TextBox^ txtCategory;
	private: System::Windows::Forms::Label^ lblManufacturerCap;
	private: System::Windows::Forms::TextBox^ txtManufacturer;
	private: System::Windows::Forms::Label^ lblActiveIngredientCap;
	private: System::Windows::Forms::TextBox^ txtActiveIngredient;
	private: System::Windows::Forms::Label^ lblSellingPriceCap;
	private: System::Windows::Forms::TextBox^ txtSellingPrice;
	private: System::Windows::Forms::Label^ lblMRPCap;
	private: System::Windows::Forms::TextBox^ txtMRP;
	private: System::Windows::Forms::Label^ lblGSTCap;
	private: System::Windows::Forms::TextBox^ txtGST;
	private: System::Windows::Forms::Label^ lblMinStockCap;
	private: System::Windows::Forms::TextBox^ txtMinStock;
	private: System::Windows::Forms::Label^ lblMedSupplierCap;
	private: System::Windows::Forms::ComboBox^ cmbMedSupplier;
	private: System::Windows::Forms::Label^ lblRackLocationCap;
	private: System::Windows::Forms::TextBox^ txtRackLocation;
	private: System::Windows::Forms::Label^ lblBarcodeCap;
	private: System::Windows::Forms::TextBox^ txtBarcode;
	private: System::Windows::Forms::Label^ lblHSNCap;
	private: System::Windows::Forms::TextBox^ txtHSN;
	private: System::Windows::Forms::Label^ lblRecentMedTitle;
	private: System::Windows::Forms::DataGridView^ dgvRecentMedicines;

	private: System::Windows::Forms::Button^ button8;
	private: System::Windows::Forms::Panel^ panelManageMedicines;
	private: System::Windows::Forms::Button^ button7;
	private: System::Windows::Forms::Button^ button6;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::TextBox^ txtSearch;
	private: System::Windows::Forms::Panel^ panelSales;
	private: System::Windows::Forms::TextBox^ txtSaleMedID;
	private: System::Windows::Forms::TextBox^ txtSaleQty;
	private: System::Windows::Forms::TextBox^ txtStaffName;
	private: System::Windows::Forms::ComboBox^ cmbPaymentMethod;
	private: System::Windows::Forms::Button^ btnSell;
	private: System::Windows::Forms::Label^ lblSaleResult;
	private: System::Windows::Forms::Label^ lblSalesTitle;
	private: System::Windows::Forms::Panel^ panelSalesReport;
	private: System::Windows::Forms::Button^ btnSalesReport;
	private: System::Windows::Forms::Label^ lblReportTitle;
	private: System::Windows::Forms::Label^ lblTotalSales;
	private: System::Windows::Forms::Label^ lblTotalRevenue;
	private: System::Windows::Forms::Label^ lblTotalProfit;
	private: System::Windows::Forms::DataGridView^ dgvSalesReport;
	private: System::Windows::Forms::Button^ btnRefreshReport;

		   // ===== Suppliers (expanded) =====
	private: System::Windows::Forms::Panel^ panelSuppliers;
	private: System::Windows::Forms::Button^ btnSuppliers;
	private: System::Windows::Forms::Label^ lblSuppliersTitle;
	private: System::Windows::Forms::Label^ lblSNameCap;
	private: System::Windows::Forms::TextBox^ txtSupplierName;
	private: System::Windows::Forms::Label^ lblSPhoneCap;
	private: System::Windows::Forms::TextBox^ txtSupplierPhone;
	private: System::Windows::Forms::Label^ lblSAddressCap;
	private: System::Windows::Forms::TextBox^ txtSupplierAddress;
	private: System::Windows::Forms::Label^ lblSCompanyCap;
	private: System::Windows::Forms::TextBox^ txtSupplierCompany;
	private: System::Windows::Forms::Label^ lblSEmailCap;
	private: System::Windows::Forms::TextBox^ txtSupplierEmail;
	private: System::Windows::Forms::Label^ lblSGSTINCap;
	private: System::Windows::Forms::TextBox^ txtSupplierGSTIN;
	private: System::Windows::Forms::Label^ lblSBalanceCap;
	private: System::Windows::Forms::TextBox^ txtSupplierBalance;
	private: System::Windows::Forms::Button^ btnSaveSupplier;
	private: System::Windows::Forms::DataGridView^ dgvSuppliers;
	private: System::Windows::Forms::Button^ btnDeleteSupplier;

	private: System::Windows::Forms::Panel^ panelInventory;
	private: System::Windows::Forms::DataGridView^ dgvInventory;
	private: System::Windows::Forms::Label^ lblInventoryTitle;
	private: System::Windows::Forms::Button^ btnRefreshInventory;
	private: System::Windows::Forms::Button^ btnHome;
	private: System::Windows::Forms::Button^ btnTheme;
	private: System::Windows::Forms::Button^ btnBackup;
	private: System::Windows::Forms::Button^ btnManageUsers;
	private: System::Windows::Forms::Button^ btnPurchases;
	private: System::Windows::Forms::Button^ btnViewBatches;
	private: System::Windows::Forms::Button^ btnPurchaseHistory;
	private: System::Windows::Forms::Button^ btnMarkPaid;
	private: System::ComponentModel::IContainer^ components;

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->button1 = (gcnew System::Windows::Forms::Button());
			   this->button2 = (gcnew System::Windows::Forms::Button());
			   this->button3 = (gcnew System::Windows::Forms::Button());
			   this->label1 = (gcnew System::Windows::Forms::Label());
			   this->panel1 = (gcnew System::Windows::Forms::Panel());
			   this->btnHome = (gcnew System::Windows::Forms::Button());
			   this->btnTheme = (gcnew System::Windows::Forms::Button());
			   this->btnBackup = (gcnew System::Windows::Forms::Button());
			   this->button8 = (gcnew System::Windows::Forms::Button());
			   this->button4 = (gcnew System::Windows::Forms::Button());
			   this->btnManageUsers = (gcnew System::Windows::Forms::Button());
			   this->btnPurchases = (gcnew System::Windows::Forms::Button());
			   this->btnSalesReport = (gcnew System::Windows::Forms::Button());
			   this->btnSuppliers = (gcnew System::Windows::Forms::Button());
			   this->panel2 = (gcnew System::Windows::Forms::Panel());

			   this->pnlHome = (gcnew System::Windows::Forms::Panel());
			   this->pnlToday = (gcnew System::Windows::Forms::Panel());
			   this->lblTodayTitle = (gcnew System::Windows::Forms::Label());
			   this->lblTodayValue = (gcnew System::Windows::Forms::Label());
			   this->pnlInvoices = (gcnew System::Windows::Forms::Panel());
			   this->lblInvoicesTitle = (gcnew System::Windows::Forms::Label());
			   this->lblInvoicesValue = (gcnew System::Windows::Forms::Label());
			   this->pnlProducts = (gcnew System::Windows::Forms::Panel());
			   this->lblProductsTitle = (gcnew System::Windows::Forms::Label());
			   this->lblProductsValue = (gcnew System::Windows::Forms::Label());
			   this->pnlLowStock = (gcnew System::Windows::Forms::Panel());
			   this->lblLowStockTitle = (gcnew System::Windows::Forms::Label());
			   this->lblLowStockValue = (gcnew System::Windows::Forms::Label());
			   this->pnlExpiring = (gcnew System::Windows::Forms::Panel());
			   this->lblExpiringTitle = (gcnew System::Windows::Forms::Label());
			   this->lblExpiringValue = (gcnew System::Windows::Forms::Label());
			   this->pnlWeekSales = (gcnew System::Windows::Forms::Panel());
			   this->lblWeekTitle = (gcnew System::Windows::Forms::Label());
			   this->lblWeekValue = (gcnew System::Windows::Forms::Label());
			   this->pnlMonthSales = (gcnew System::Windows::Forms::Panel());
			   this->lblMonthTitle = (gcnew System::Windows::Forms::Label());
			   this->lblMonthValue = (gcnew System::Windows::Forms::Label());
			   this->pnlProfit = (gcnew System::Windows::Forms::Panel());
			   this->lblProfitTitle = (gcnew System::Windows::Forms::Label());
			   this->lblProfitValue = (gcnew System::Windows::Forms::Label());
			   this->pnlTopSelling = (gcnew System::Windows::Forms::Panel());
			   this->lblTopSellingTitle = (gcnew System::Windows::Forms::Label());
			   this->dgvTopSelling = (gcnew System::Windows::Forms::DataGridView());
			   this->pnlPayments = (gcnew System::Windows::Forms::Panel());
			   this->lblPaymentsTitle = (gcnew System::Windows::Forms::Label());
			   this->dgvPayments = (gcnew System::Windows::Forms::DataGridView());

			   this->pnlAddMedicine = (gcnew System::Windows::Forms::Panel());
			   this->label14 = (gcnew System::Windows::Forms::Label());
			   this->label13 = (gcnew System::Windows::Forms::Label());
			   this->button5 = (gcnew System::Windows::Forms::Button());
			   this->lblMedIDCap = (gcnew System::Windows::Forms::Label());
			   this->txtMedicineID = (gcnew System::Windows::Forms::TextBox());
			   this->lblMedNameCap = (gcnew System::Windows::Forms::Label());
			   this->txtMedName = (gcnew System::Windows::Forms::TextBox());
			   this->lblGenericNameCap = (gcnew System::Windows::Forms::Label());
			   this->txtGenericName = (gcnew System::Windows::Forms::TextBox());
			   this->lblBrandCap = (gcnew System::Windows::Forms::Label());
			   this->txtBrand = (gcnew System::Windows::Forms::TextBox());
			   this->lblCategoryCap = (gcnew System::Windows::Forms::Label());
			   this->txtCategory = (gcnew System::Windows::Forms::TextBox());
			   this->lblManufacturerCap = (gcnew System::Windows::Forms::Label());
			   this->txtManufacturer = (gcnew System::Windows::Forms::TextBox());
			   this->lblActiveIngredientCap = (gcnew System::Windows::Forms::Label());
			   this->txtActiveIngredient = (gcnew System::Windows::Forms::TextBox());
			   this->lblSellingPriceCap = (gcnew System::Windows::Forms::Label());
			   this->txtSellingPrice = (gcnew System::Windows::Forms::TextBox());
			   this->lblMRPCap = (gcnew System::Windows::Forms::Label());
			   this->txtMRP = (gcnew System::Windows::Forms::TextBox());
			   this->lblGSTCap = (gcnew System::Windows::Forms::Label());
			   this->txtGST = (gcnew System::Windows::Forms::TextBox());
			   this->lblMinStockCap = (gcnew System::Windows::Forms::Label());
			   this->txtMinStock = (gcnew System::Windows::Forms::TextBox());
			   this->lblMedSupplierCap = (gcnew System::Windows::Forms::Label());
			   this->cmbMedSupplier = (gcnew System::Windows::Forms::ComboBox());
			   this->lblRackLocationCap = (gcnew System::Windows::Forms::Label());
			   this->txtRackLocation = (gcnew System::Windows::Forms::TextBox());
			   this->lblBarcodeCap = (gcnew System::Windows::Forms::Label());
			   this->txtBarcode = (gcnew System::Windows::Forms::TextBox());
			   this->lblHSNCap = (gcnew System::Windows::Forms::Label());
			   this->txtHSN = (gcnew System::Windows::Forms::TextBox());
			   this->lblRecentMedTitle = (gcnew System::Windows::Forms::Label());
			   this->dgvRecentMedicines = (gcnew System::Windows::Forms::DataGridView());

			   this->panelManageMedicines = (gcnew System::Windows::Forms::Panel());
			   this->txtSearch = (gcnew System::Windows::Forms::TextBox());
			   this->button7 = (gcnew System::Windows::Forms::Button());
			   this->button6 = (gcnew System::Windows::Forms::Button());
			   this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			   this->panelSales = (gcnew System::Windows::Forms::Panel());
			   this->lblSalesTitle = (gcnew System::Windows::Forms::Label());
			   this->txtSaleMedID = (gcnew System::Windows::Forms::TextBox());
			   this->txtSaleQty = (gcnew System::Windows::Forms::TextBox());
			   this->txtStaffName = (gcnew System::Windows::Forms::TextBox());
			   this->cmbPaymentMethod = (gcnew System::Windows::Forms::ComboBox());
			   this->btnSell = (gcnew System::Windows::Forms::Button());
			   this->lblSaleResult = (gcnew System::Windows::Forms::Label());
			   this->panelSalesReport = (gcnew System::Windows::Forms::Panel());
			   this->lblReportTitle = (gcnew System::Windows::Forms::Label());
			   this->lblTotalSales = (gcnew System::Windows::Forms::Label());
			   this->lblTotalRevenue = (gcnew System::Windows::Forms::Label());
			   this->lblTotalProfit = (gcnew System::Windows::Forms::Label());
			   this->btnRefreshReport = (gcnew System::Windows::Forms::Button());
			   this->dgvSalesReport = (gcnew System::Windows::Forms::DataGridView());

			   this->panelSuppliers = (gcnew System::Windows::Forms::Panel());
			   this->lblSuppliersTitle = (gcnew System::Windows::Forms::Label());
			   this->lblSNameCap = (gcnew System::Windows::Forms::Label());
			   this->txtSupplierName = (gcnew System::Windows::Forms::TextBox());
			   this->lblSPhoneCap = (gcnew System::Windows::Forms::Label());
			   this->txtSupplierPhone = (gcnew System::Windows::Forms::TextBox());
			   this->lblSAddressCap = (gcnew System::Windows::Forms::Label());
			   this->txtSupplierAddress = (gcnew System::Windows::Forms::TextBox());
			   this->lblSCompanyCap = (gcnew System::Windows::Forms::Label());
			   this->txtSupplierCompany = (gcnew System::Windows::Forms::TextBox());
			   this->lblSEmailCap = (gcnew System::Windows::Forms::Label());
			   this->txtSupplierEmail = (gcnew System::Windows::Forms::TextBox());
			   this->lblSGSTINCap = (gcnew System::Windows::Forms::Label());
			   this->txtSupplierGSTIN = (gcnew System::Windows::Forms::TextBox());
			   this->lblSBalanceCap = (gcnew System::Windows::Forms::Label());
			   this->txtSupplierBalance = (gcnew System::Windows::Forms::TextBox());
			   this->btnSaveSupplier = (gcnew System::Windows::Forms::Button());
			   this->btnDeleteSupplier = (gcnew System::Windows::Forms::Button());
			   this->dgvSuppliers = (gcnew System::Windows::Forms::DataGridView());

			   this->panelInventory = (gcnew System::Windows::Forms::Panel());
			   this->lblInventoryTitle = (gcnew System::Windows::Forms::Label());
			   this->btnRefreshInventory = (gcnew System::Windows::Forms::Button());
			   this->dgvInventory = (gcnew System::Windows::Forms::DataGridView());

			   this->panel1->SuspendLayout();
			   this->panel2->SuspendLayout();
			   this->pnlHome->SuspendLayout();
			   this->pnlToday->SuspendLayout();
			   this->pnlInvoices->SuspendLayout();
			   this->pnlProducts->SuspendLayout();
			   this->pnlLowStock->SuspendLayout();
			   this->pnlExpiring->SuspendLayout();
			   this->pnlWeekSales->SuspendLayout();
			   this->pnlMonthSales->SuspendLayout();
			   this->pnlProfit->SuspendLayout();
			   this->pnlTopSelling->SuspendLayout();
			   this->pnlPayments->SuspendLayout();
			   this->pnlAddMedicine->SuspendLayout();
			   this->panelManageMedicines->SuspendLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			   this->panelSales->SuspendLayout();
			   this->panelSalesReport->SuspendLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSalesReport))->BeginInit();
			   this->panelSuppliers->SuspendLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSuppliers))->BeginInit();
			   this->panelInventory->SuspendLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvInventory))->BeginInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvRecentMedicines))->BeginInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvTopSelling))->BeginInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPayments))->BeginInit();
			   this->SuspendLayout();
			   // 
			   // button1
			   // 
			   this->button1->BackColor = System::Drawing::Color::FromArgb(25, 42, 71);
			   this->button1->FlatAppearance->BorderSize = 0;
			   this->button1->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->button1->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->button1->ForeColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->button1->Location = System::Drawing::Point(1, 150);
			   this->button1->Name = L"button1";
			   this->button1->Size = System::Drawing::Size(199, 46);
			   this->button1->TabIndex = 0;
			   this->button1->Text = L"Add Medicine";
			   this->button1->UseVisualStyleBackColor = false;
			   this->button1->Click += gcnew System::EventHandler(this, &Dashboard::button1_Click);
			   // 
			   // button2
			   // 
			   this->button2->BackColor = System::Drawing::Color::FromArgb(25, 42, 71);
			   this->button2->FlatAppearance->BorderSize = 0;
			   this->button2->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->button2->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->button2->ForeColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->button2->Location = System::Drawing::Point(1, 270);
			   this->button2->Name = L"button2";
			   this->button2->Size = System::Drawing::Size(199, 46);
			   this->button2->TabIndex = 1;
			   this->button2->Text = L"Sales and Billing";
			   this->button2->UseVisualStyleBackColor = false;
			   this->button2->Click += gcnew System::EventHandler(this, &Dashboard::button2_Click);
			   // 
			   // button3
			   // 
			   this->button3->BackColor = System::Drawing::Color::FromArgb(25, 42, 71);
			   this->button3->FlatAppearance->BorderSize = 0;
			   this->button3->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->button3->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->button3->ForeColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->button3->Location = System::Drawing::Point(3, 506);
			   this->button3->Name = L"button3";
			   this->button3->Size = System::Drawing::Size(199, 46);
			   this->button3->TabIndex = 2;
			   this->button3->Text = L"Inventory";
			   this->button3->UseVisualStyleBackColor = false;
			   this->button3->Click += gcnew System::EventHandler(this, &Dashboard::button3_Click);
			   // 
			   // label1
			   // 
			   this->label1->AutoSize = true;
			   this->label1->Font = (gcnew System::Drawing::Font(L"Bell MT", 18));
			   this->label1->ForeColor = System::Drawing::Color::White;
			   this->label1->Location = System::Drawing::Point(219, 28);
			   this->label1->Name = L"label1";
			   this->label1->Size = System::Drawing::Size(454, 41);
			   this->label1->TabIndex = 3;
			   this->label1->Text = L"Smart Pharmacy - Dashboard";
			   // 
			   // panel1
			   // 
			   this->panel1->BackColor = System::Drawing::Color::FromArgb(25, 42, 71);
			   this->panel1->Controls->Add(this->btnHome);
			   this->panel1->Controls->Add(this->btnTheme);
			   this->panel1->Controls->Add(this->btnBackup);
			   this->panel1->Controls->Add(this->button8);
			   this->panel1->Controls->Add(this->button4);
			   this->panel1->Controls->Add(this->button1);
			   this->panel1->Controls->Add(this->button2);
			   this->panel1->Controls->Add(this->button3);
			   this->panel1->Controls->Add(this->btnManageUsers);
			   this->panel1->Controls->Add(this->btnPurchases);
			   this->panel1->Controls->Add(this->btnSalesReport);
			   this->panel1->Controls->Add(this->btnSuppliers);
			   this->panel1->Dock = System::Windows::Forms::DockStyle::Left;
			   this->panel1->Location = System::Drawing::Point(0, 0);
			   this->panel1->Name = L"panel1";
			   this->panel1->Size = System::Drawing::Size(200, 868);
			   this->panel1->TabIndex = 4;
			   // 
			   // btnHome
			   // 
			   this->btnHome->BackColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->btnHome->FlatAppearance->BorderSize = 0;
			   this->btnHome->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->btnHome->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnHome->ForeColor = System::Drawing::Color::White;
			   this->btnHome->Location = System::Drawing::Point(25, 60);
			   this->btnHome->Name = L"btnHome";
			   this->btnHome->Size = System::Drawing::Size(150, 40);
			   this->btnHome->TabIndex = 17;
			   this->btnHome->Text = L"Home";
			   this->btnHome->UseVisualStyleBackColor = false;
			   this->btnHome->Click += gcnew System::EventHandler(this, &Dashboard::btnHome_Click);
			   // 
			   // btnTheme
			   // 
			   this->btnTheme->BackColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->btnTheme->FlatAppearance->BorderSize = 0;
			   this->btnTheme->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnTheme->ForeColor = System::Drawing::Color::White;
			   this->btnTheme->Location = System::Drawing::Point(25, 720);
			   this->btnTheme->Name = L"btnTheme";
			   this->btnTheme->Size = System::Drawing::Size(150, 40);
			   this->btnTheme->TabIndex = 16;
			   this->btnTheme->Text = L"Dark Mode";
			   this->btnTheme->UseVisualStyleBackColor = false;
			   this->btnTheme->Click += gcnew System::EventHandler(this, &Dashboard::btnTheme_Click);
			   // 
			   // btnBackup
			   // 
			   this->btnBackup->BackColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->btnBackup->FlatAppearance->BorderSize = 0;
			   this->btnBackup->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->btnBackup->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnBackup->ForeColor = System::Drawing::Color::White;
			   this->btnBackup->Location = System::Drawing::Point(25, 670);
			   this->btnBackup->Name = L"btnBackup";
			   this->btnBackup->Size = System::Drawing::Size(150, 40);
			   this->btnBackup->TabIndex = 18;
			   this->btnBackup->Text = L"Backup DB";
			   this->btnBackup->UseVisualStyleBackColor = false;
			   this->btnBackup->Click += gcnew System::EventHandler(this, &Dashboard::btnBackup_Click);
			   // 
			   // button8
			   // 
			   this->button8->BackColor = System::Drawing::Color::FromArgb(25, 42, 71);
			   this->button8->FlatAppearance->BorderSize = 0;
			   this->button8->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->button8->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->button8->ForeColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->button8->Location = System::Drawing::Point(1, 210);
			   this->button8->Name = L"button8";
			   this->button8->Size = System::Drawing::Size(199, 46);
			   this->button8->TabIndex = 13;
			   this->button8->Text = L"Manage Medicines";
			   this->button8->UseVisualStyleBackColor = false;
			   this->button8->Click += gcnew System::EventHandler(this, &Dashboard::button8_Click);
			   // 
			   // button4
			   // 
			   this->button4->BackColor = System::Drawing::Color::FromArgb(25, 42, 71);
			   this->button4->FlatAppearance->BorderSize = 0;
			   this->button4->FlatAppearance->MouseOverBackColor = System::Drawing::Color::Firebrick;
			   this->button4->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->button4->ForeColor = System::Drawing::Color::FromArgb(224, 75, 74);
			   this->button4->Location = System::Drawing::Point(42, 800);
			   this->button4->Name = L"button4";
			   this->button4->Size = System::Drawing::Size(98, 37);
			   this->button4->TabIndex = 5;
			   this->button4->Text = L"Log Out";
			   this->button4->UseVisualStyleBackColor = false;
			   this->button4->Click += gcnew System::EventHandler(this, &Dashboard::button4_Click);
			   // 
			   // btnManageUsers
			   // 
			   this->btnManageUsers->BackColor = System::Drawing::Color::FromArgb(25, 42, 71);
			   this->btnManageUsers->FlatAppearance->BorderSize = 0;
			   this->btnManageUsers->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->btnManageUsers->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnManageUsers->ForeColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->btnManageUsers->Location = System::Drawing::Point(3, 564);
			   this->btnManageUsers->Name = L"btnManageUsers";
			   this->btnManageUsers->Size = System::Drawing::Size(199, 46);
			   this->btnManageUsers->TabIndex = 2;
			   this->btnManageUsers->Text = L"Manage Users";
			   this->btnManageUsers->UseVisualStyleBackColor = false;
			   this->btnManageUsers->Click += gcnew System::EventHandler(this, &Dashboard::btnManageUsers_Click);
			   // 
			   // btnPurchases
			   // 
			   this->btnPurchases->BackColor = System::Drawing::Color::FromArgb(25, 42, 71);
			   this->btnPurchases->FlatAppearance->BorderSize = 0;
			   this->btnPurchases->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->btnPurchases->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnPurchases->ForeColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->btnPurchases->Location = System::Drawing::Point(1, 448);
			   this->btnPurchases->Name = L"btnPurchases";
			   this->btnPurchases->Size = System::Drawing::Size(199, 46);
			   this->btnPurchases->TabIndex = 19;
			   this->btnPurchases->Text = L"Purchase Orders";
			   this->btnPurchases->UseVisualStyleBackColor = false;
			   this->btnPurchases->Click += gcnew System::EventHandler(this, &Dashboard::btnPurchases_Click);
			   // 
			   // btnSalesReport
			   // 
			   this->btnSalesReport->BackColor = System::Drawing::Color::FromArgb(25, 42, 71);
			   this->btnSalesReport->FlatAppearance->BorderSize = 0;
			   this->btnSalesReport->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->btnSalesReport->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnSalesReport->ForeColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->btnSalesReport->Location = System::Drawing::Point(1, 330);
			   this->btnSalesReport->Name = L"btnSalesReport";
			   this->btnSalesReport->Size = System::Drawing::Size(199, 46);
			   this->btnSalesReport->TabIndex = 14;
			   this->btnSalesReport->Text = L"Sales Report";
			   this->btnSalesReport->UseVisualStyleBackColor = false;
			   this->btnSalesReport->Click += gcnew System::EventHandler(this, &Dashboard::btnSalesReport_Click);
			   // 
			   // btnSuppliers
			   // 
			   this->btnSuppliers->BackColor = System::Drawing::Color::FromArgb(25, 42, 71);
			   this->btnSuppliers->FlatAppearance->BorderSize = 0;
			   this->btnSuppliers->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->btnSuppliers->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnSuppliers->ForeColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->btnSuppliers->Location = System::Drawing::Point(1, 390);
			   this->btnSuppliers->Name = L"btnSuppliers";
			   this->btnSuppliers->Size = System::Drawing::Size(199, 46);
			   this->btnSuppliers->TabIndex = 15;
			   this->btnSuppliers->Text = L"Suppliers";
			   this->btnSuppliers->UseVisualStyleBackColor = false;
			   this->btnSuppliers->Click += gcnew System::EventHandler(this, &Dashboard::btnSuppliers_Click);
			   // 
			   // panel2
			   // 
			   this->panel2->BackColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->panel2->Controls->Add(this->label1);
			   this->panel2->Dock = System::Windows::Forms::DockStyle::Top;
			   this->panel2->Location = System::Drawing::Point(200, 0);
			   this->panel2->Name = L"panel2";
			   this->panel2->Size = System::Drawing::Size(982, 98);
			   this->panel2->TabIndex = 3;
			   this->panel2->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &Dashboard::panel2_Paint);
			   // 
			   // pnlHome
			   // 
			   this->pnlHome->BackColor = System::Drawing::Color::WhiteSmoke;
			   this->pnlHome->Controls->Add(this->pnlToday);
			   this->pnlHome->Controls->Add(this->pnlInvoices);
			   this->pnlHome->Controls->Add(this->pnlProducts);
			   this->pnlHome->Controls->Add(this->pnlLowStock);
			   this->pnlHome->Controls->Add(this->pnlExpiring);
			   this->pnlHome->Controls->Add(this->pnlWeekSales);
			   this->pnlHome->Controls->Add(this->pnlMonthSales);
			   this->pnlHome->Controls->Add(this->pnlProfit);
			   this->pnlHome->Controls->Add(this->pnlTopSelling);
			   this->pnlHome->Controls->Add(this->pnlPayments);
			   this->pnlHome->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->pnlHome->Location = System::Drawing::Point(200, 98);
			   this->pnlHome->Name = L"pnlHome";
			   this->pnlHome->Size = System::Drawing::Size(982, 770);
			   this->pnlHome->TabIndex = 6;
			   // 
			   // pnlToday
			   // 
			   this->pnlToday->BackColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->pnlToday->Controls->Add(this->lblTodayTitle);
			   this->pnlToday->Controls->Add(this->lblTodayValue);
			   this->pnlToday->Location = System::Drawing::Point(20, 20);
			   this->pnlToday->Name = L"pnlToday";
			   this->pnlToday->Size = System::Drawing::Size(220, 130);
			   this->pnlToday->TabIndex = 0;
			   this->lblTodayTitle->AutoSize = true;
			   this->lblTodayTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			   this->lblTodayTitle->ForeColor = System::Drawing::Color::White;
			   this->lblTodayTitle->Location = System::Drawing::Point(15, 14);
			   this->lblTodayTitle->Name = L"lblTodayTitle";
			   this->lblTodayTitle->Size = System::Drawing::Size(140, 20);
			   this->lblTodayTitle->TabIndex = 0;
			   this->lblTodayTitle->Text = L"\U0001F4B0 Today\'s Sales";
			   this->lblTodayValue->AutoSize = true;
			   this->lblTodayValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 20, System::Drawing::FontStyle::Bold));
			   this->lblTodayValue->ForeColor = System::Drawing::Color::White;
			   this->lblTodayValue->Location = System::Drawing::Point(15, 55);
			   this->lblTodayValue->Name = L"lblTodayValue";
			   this->lblTodayValue->Size = System::Drawing::Size(70, 37);
			   this->lblTodayValue->TabIndex = 1;
			   this->lblTodayValue->Text = L"\u20B90.00";
			   // 
			   // pnlInvoices
			   // 
			   this->pnlInvoices->BackColor = System::Drawing::Color::FromArgb(41, 128, 185);
			   this->pnlInvoices->Controls->Add(this->lblInvoicesTitle);
			   this->pnlInvoices->Controls->Add(this->lblInvoicesValue);
			   this->pnlInvoices->Location = System::Drawing::Point(260, 20);
			   this->pnlInvoices->Name = L"pnlInvoices";
			   this->pnlInvoices->Size = System::Drawing::Size(220, 130);
			   this->pnlInvoices->TabIndex = 1;
			   this->lblInvoicesTitle->AutoSize = true;
			   this->lblInvoicesTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			   this->lblInvoicesTitle->ForeColor = System::Drawing::Color::White;
			   this->lblInvoicesTitle->Location = System::Drawing::Point(15, 14);
			   this->lblInvoicesTitle->Name = L"lblInvoicesTitle";
			   this->lblInvoicesTitle->Size = System::Drawing::Size(130, 20);
			   this->lblInvoicesTitle->TabIndex = 0;
			   this->lblInvoicesTitle->Text = L"\U0001F9FE Invoices Today";
			   this->lblInvoicesValue->AutoSize = true;
			   this->lblInvoicesValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 22, System::Drawing::FontStyle::Bold));
			   this->lblInvoicesValue->ForeColor = System::Drawing::Color::White;
			   this->lblInvoicesValue->Location = System::Drawing::Point(15, 55);
			   this->lblInvoicesValue->Name = L"lblInvoicesValue";
			   this->lblInvoicesValue->Size = System::Drawing::Size(40, 41);
			   this->lblInvoicesValue->TabIndex = 1;
			   this->lblInvoicesValue->Text = L"0";
			   // 
			   // pnlProducts
			   // 
			   this->pnlProducts->BackColor = System::Drawing::Color::FromArgb(214, 93, 129);
			   this->pnlProducts->Controls->Add(this->lblProductsTitle);
			   this->pnlProducts->Controls->Add(this->lblProductsValue);
			   this->pnlProducts->Location = System::Drawing::Point(500, 20);
			   this->pnlProducts->Name = L"pnlProducts";
			   this->pnlProducts->Size = System::Drawing::Size(220, 130);
			   this->pnlProducts->TabIndex = 2;
			   this->lblProductsTitle->AutoSize = true;
			   this->lblProductsTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			   this->lblProductsTitle->ForeColor = System::Drawing::Color::White;
			   this->lblProductsTitle->Location = System::Drawing::Point(15, 14);
			   this->lblProductsTitle->Name = L"lblProductsTitle";
			   this->lblProductsTitle->Size = System::Drawing::Size(150, 20);
			   this->lblProductsTitle->TabIndex = 0;
			   this->lblProductsTitle->Text = L"\U0001F48A Total Products";
			   this->lblProductsValue->AutoSize = true;
			   this->lblProductsValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 22, System::Drawing::FontStyle::Bold));
			   this->lblProductsValue->ForeColor = System::Drawing::Color::White;
			   this->lblProductsValue->Location = System::Drawing::Point(15, 55);
			   this->lblProductsValue->Name = L"lblProductsValue";
			   this->lblProductsValue->Size = System::Drawing::Size(40, 41);
			   this->lblProductsValue->TabIndex = 1;
			   this->lblProductsValue->Text = L"0";
			   // 
			   // pnlLowStock
			   // 
			   this->pnlLowStock->BackColor = System::Drawing::Color::FromArgb(243, 156, 18);
			   this->pnlLowStock->Controls->Add(this->lblLowStockTitle);
			   this->pnlLowStock->Controls->Add(this->lblLowStockValue);
			   this->pnlLowStock->Location = System::Drawing::Point(740, 20);
			   this->pnlLowStock->Name = L"pnlLowStock";
			   this->pnlLowStock->Size = System::Drawing::Size(220, 130);
			   this->pnlLowStock->TabIndex = 3;
			   this->lblLowStockTitle->AutoSize = true;
			   this->lblLowStockTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			   this->lblLowStockTitle->ForeColor = System::Drawing::Color::White;
			   this->lblLowStockTitle->Location = System::Drawing::Point(15, 14);
			   this->lblLowStockTitle->Name = L"lblLowStockTitle";
			   this->lblLowStockTitle->Size = System::Drawing::Size(110, 20);
			   this->lblLowStockTitle->TabIndex = 0;
			   this->lblLowStockTitle->Text = L"\u26A0 Low Stock";
			   this->lblLowStockValue->AutoSize = true;
			   this->lblLowStockValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 22, System::Drawing::FontStyle::Bold));
			   this->lblLowStockValue->ForeColor = System::Drawing::Color::White;
			   this->lblLowStockValue->Location = System::Drawing::Point(15, 55);
			   this->lblLowStockValue->Name = L"lblLowStockValue";
			   this->lblLowStockValue->Size = System::Drawing::Size(40, 41);
			   this->lblLowStockValue->TabIndex = 1;
			   this->lblLowStockValue->Text = L"0";
			   // 
			   // pnlExpiring
			   // 
			   this->pnlExpiring->BackColor = System::Drawing::Color::FromArgb(231, 111, 81);
			   this->pnlExpiring->Controls->Add(this->lblExpiringTitle);
			   this->pnlExpiring->Controls->Add(this->lblExpiringValue);
			   this->pnlExpiring->Location = System::Drawing::Point(20, 170);
			   this->pnlExpiring->Name = L"pnlExpiring";
			   this->pnlExpiring->Size = System::Drawing::Size(220, 130);
			   this->pnlExpiring->TabIndex = 4;
			   this->lblExpiringTitle->AutoSize = true;
			   this->lblExpiringTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			   this->lblExpiringTitle->ForeColor = System::Drawing::Color::White;
			   this->lblExpiringTitle->Location = System::Drawing::Point(15, 14);
			   this->lblExpiringTitle->Name = L"lblExpiringTitle";
			   this->lblExpiringTitle->Size = System::Drawing::Size(140, 20);
			   this->lblExpiringTitle->TabIndex = 0;
			   this->lblExpiringTitle->Text = L"\U0001F534 Expiring Soon";
			   this->lblExpiringValue->AutoSize = true;
			   this->lblExpiringValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 22, System::Drawing::FontStyle::Bold));
			   this->lblExpiringValue->ForeColor = System::Drawing::Color::White;
			   this->lblExpiringValue->Location = System::Drawing::Point(15, 55);
			   this->lblExpiringValue->Name = L"lblExpiringValue";
			   this->lblExpiringValue->Size = System::Drawing::Size(40, 41);
			   this->lblExpiringValue->TabIndex = 1;
			   this->lblExpiringValue->Text = L"0";
			   // 
			   // pnlWeekSales
			   // 
			   this->pnlWeekSales->BackColor = System::Drawing::Color::FromArgb(52, 152, 219);
			   this->pnlWeekSales->Controls->Add(this->lblWeekTitle);
			   this->pnlWeekSales->Controls->Add(this->lblWeekValue);
			   this->pnlWeekSales->Location = System::Drawing::Point(260, 170);
			   this->pnlWeekSales->Name = L"pnlWeekSales";
			   this->pnlWeekSales->Size = System::Drawing::Size(220, 130);
			   this->pnlWeekSales->TabIndex = 5;
			   this->lblWeekTitle->AutoSize = true;
			   this->lblWeekTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			   this->lblWeekTitle->ForeColor = System::Drawing::Color::White;
			   this->lblWeekTitle->Location = System::Drawing::Point(15, 14);
			   this->lblWeekTitle->Name = L"lblWeekTitle";
			   this->lblWeekTitle->Size = System::Drawing::Size(140, 20);
			   this->lblWeekTitle->TabIndex = 0;
			   this->lblWeekTitle->Text = L"\U0001F4C8 This Week";
			   this->lblWeekValue->AutoSize = true;
			   this->lblWeekValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold));
			   this->lblWeekValue->ForeColor = System::Drawing::Color::White;
			   this->lblWeekValue->Location = System::Drawing::Point(15, 58);
			   this->lblWeekValue->Name = L"lblWeekValue";
			   this->lblWeekValue->Size = System::Drawing::Size(70, 33);
			   this->lblWeekValue->TabIndex = 1;
			   this->lblWeekValue->Text = L"\u20B90.00";
			   // 
			   // pnlMonthSales
			   // 
			   this->pnlMonthSales->BackColor = System::Drawing::Color::FromArgb(142, 124, 195);
			   this->pnlMonthSales->Controls->Add(this->lblMonthTitle);
			   this->pnlMonthSales->Controls->Add(this->lblMonthValue);
			   this->pnlMonthSales->Location = System::Drawing::Point(500, 170);
			   this->pnlMonthSales->Name = L"pnlMonthSales";
			   this->pnlMonthSales->Size = System::Drawing::Size(220, 130);
			   this->pnlMonthSales->TabIndex = 6;
			   this->lblMonthTitle->AutoSize = true;
			   this->lblMonthTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			   this->lblMonthTitle->ForeColor = System::Drawing::Color::White;
			   this->lblMonthTitle->Location = System::Drawing::Point(15, 14);
			   this->lblMonthTitle->Name = L"lblMonthTitle";
			   this->lblMonthTitle->Size = System::Drawing::Size(140, 20);
			   this->lblMonthTitle->TabIndex = 0;
			   this->lblMonthTitle->Text = L"\U0001F4C8 This Month";
			   this->lblMonthValue->AutoSize = true;
			   this->lblMonthValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold));
			   this->lblMonthValue->ForeColor = System::Drawing::Color::White;
			   this->lblMonthValue->Location = System::Drawing::Point(15, 58);
			   this->lblMonthValue->Name = L"lblMonthValue";
			   this->lblMonthValue->Size = System::Drawing::Size(70, 33);
			   this->lblMonthValue->TabIndex = 1;
			   this->lblMonthValue->Text = L"\u20B90.00";
			   // 
			   // pnlProfit
			   // 
			   this->pnlProfit->BackColor = System::Drawing::Color::FromArgb(212, 172, 13);
			   this->pnlProfit->Controls->Add(this->lblProfitTitle);
			   this->pnlProfit->Controls->Add(this->lblProfitValue);
			   this->pnlProfit->Location = System::Drawing::Point(740, 170);
			   this->pnlProfit->Name = L"pnlProfit";
			   this->pnlProfit->Size = System::Drawing::Size(220, 130);
			   this->pnlProfit->TabIndex = 7;
			   this->lblProfitTitle->AutoSize = true;
			   this->lblProfitTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			   this->lblProfitTitle->ForeColor = System::Drawing::Color::White;
			   this->lblProfitTitle->Location = System::Drawing::Point(15, 14);
			   this->lblProfitTitle->Name = L"lblProfitTitle";
			   this->lblProfitTitle->Size = System::Drawing::Size(150, 20);
			   this->lblProfitTitle->TabIndex = 0;
			   this->lblProfitTitle->Text = L"\U0001F4B5 Profit Today";
			   this->lblProfitValue->AutoSize = true;
			   this->lblProfitValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold));
			   this->lblProfitValue->ForeColor = System::Drawing::Color::White;
			   this->lblProfitValue->Location = System::Drawing::Point(15, 58);
			   this->lblProfitValue->Name = L"lblProfitValue";
			   this->lblProfitValue->Size = System::Drawing::Size(70, 33);
			   this->lblProfitValue->TabIndex = 1;
			   this->lblProfitValue->Text = L"\u20B90.00";
			   // 
			   // pnlTopSelling
			   // 
			   this->pnlTopSelling->BackColor = System::Drawing::Color::White;
			   this->pnlTopSelling->Controls->Add(this->lblTopSellingTitle);
			   this->pnlTopSelling->Controls->Add(this->dgvTopSelling);
			   this->pnlTopSelling->Location = System::Drawing::Point(20, 320);
			   this->pnlTopSelling->Name = L"pnlTopSelling";
			   this->pnlTopSelling->Size = System::Drawing::Size(470, 400);
			   this->pnlTopSelling->TabIndex = 8;
			   this->lblTopSellingTitle->AutoSize = true;
			   this->lblTopSellingTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 13, System::Drawing::FontStyle::Bold));
			   this->lblTopSellingTitle->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblTopSellingTitle->Location = System::Drawing::Point(15, 12);
			   this->lblTopSellingTitle->Name = L"lblTopSellingTitle";
			   this->lblTopSellingTitle->Size = System::Drawing::Size(280, 25);
			   this->lblTopSellingTitle->TabIndex = 0;
			   this->lblTopSellingTitle->Text = L"\U0001F3C6 Top-Selling Medicines";
			   this->dgvTopSelling->BackgroundColor = System::Drawing::Color::WhiteSmoke;
			   this->dgvTopSelling->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dgvTopSelling->GridColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->dgvTopSelling->Location = System::Drawing::Point(15, 50);
			   this->dgvTopSelling->Name = L"dgvTopSelling";
			   this->dgvTopSelling->ReadOnly = true;
			   this->dgvTopSelling->RowHeadersWidth = 30;
			   this->dgvTopSelling->RowTemplate->Height = 28;
			   this->dgvTopSelling->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dgvTopSelling->Size = System::Drawing::Size(440, 335);
			   this->dgvTopSelling->TabIndex = 1;
			   // 
			   // pnlPayments
			   // 
			   this->pnlPayments->BackColor = System::Drawing::Color::White;
			   this->pnlPayments->Controls->Add(this->lblPaymentsTitle);
			   this->pnlPayments->Controls->Add(this->dgvPayments);
			   this->pnlPayments->Location = System::Drawing::Point(512, 320);
			   this->pnlPayments->Name = L"pnlPayments";
			   this->pnlPayments->Size = System::Drawing::Size(470, 400);
			   this->pnlPayments->TabIndex = 9;
			   this->lblPaymentsTitle->AutoSize = true;
			   this->lblPaymentsTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 13, System::Drawing::FontStyle::Bold));
			   this->lblPaymentsTitle->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblPaymentsTitle->Location = System::Drawing::Point(15, 12);
			   this->lblPaymentsTitle->Name = L"lblPaymentsTitle";
			   this->lblPaymentsTitle->Size = System::Drawing::Size(300, 25);
			   this->lblPaymentsTitle->TabIndex = 0;
			   this->lblPaymentsTitle->Text = L"\U0001F4B3 Payments Today";
			   this->dgvPayments->BackgroundColor = System::Drawing::Color::WhiteSmoke;
			   this->dgvPayments->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dgvPayments->GridColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->dgvPayments->Location = System::Drawing::Point(15, 50);
			   this->dgvPayments->Name = L"dgvPayments";
			   this->dgvPayments->ReadOnly = true;
			   this->dgvPayments->RowHeadersWidth = 30;
			   this->dgvPayments->RowTemplate->Height = 28;
			   this->dgvPayments->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dgvPayments->Size = System::Drawing::Size(440, 335);
			   this->dgvPayments->TabIndex = 1;
			   // 
			   // pnlAddMedicine
			   // 
			   this->pnlAddMedicine->BackColor = System::Drawing::Color::WhiteSmoke;
			   this->pnlAddMedicine->Controls->Add(this->label14);
			   this->pnlAddMedicine->Controls->Add(this->label13);
			   this->pnlAddMedicine->Controls->Add(this->button5);
			   this->pnlAddMedicine->Controls->Add(this->lblMedIDCap);
			   this->pnlAddMedicine->Controls->Add(this->txtMedicineID);
			   this->pnlAddMedicine->Controls->Add(this->lblMedNameCap);
			   this->pnlAddMedicine->Controls->Add(this->txtMedName);
			   this->pnlAddMedicine->Controls->Add(this->lblGenericNameCap);
			   this->pnlAddMedicine->Controls->Add(this->txtGenericName);
			   this->pnlAddMedicine->Controls->Add(this->lblBrandCap);
			   this->pnlAddMedicine->Controls->Add(this->txtBrand);
			   this->pnlAddMedicine->Controls->Add(this->lblCategoryCap);
			   this->pnlAddMedicine->Controls->Add(this->txtCategory);
			   this->pnlAddMedicine->Controls->Add(this->lblManufacturerCap);
			   this->pnlAddMedicine->Controls->Add(this->txtManufacturer);
			   this->pnlAddMedicine->Controls->Add(this->lblActiveIngredientCap);
			   this->pnlAddMedicine->Controls->Add(this->txtActiveIngredient);
			   this->pnlAddMedicine->Controls->Add(this->lblSellingPriceCap);
			   this->pnlAddMedicine->Controls->Add(this->txtSellingPrice);
			   this->pnlAddMedicine->Controls->Add(this->lblMRPCap);
			   this->pnlAddMedicine->Controls->Add(this->txtMRP);
			   this->pnlAddMedicine->Controls->Add(this->lblGSTCap);
			   this->pnlAddMedicine->Controls->Add(this->txtGST);
			   this->pnlAddMedicine->Controls->Add(this->lblMinStockCap);
			   this->pnlAddMedicine->Controls->Add(this->txtMinStock);
			   this->pnlAddMedicine->Controls->Add(this->lblMedSupplierCap);
			   this->pnlAddMedicine->Controls->Add(this->cmbMedSupplier);
			   this->pnlAddMedicine->Controls->Add(this->lblRackLocationCap);
			   this->pnlAddMedicine->Controls->Add(this->txtRackLocation);
			   this->pnlAddMedicine->Controls->Add(this->lblBarcodeCap);
			   this->pnlAddMedicine->Controls->Add(this->txtBarcode);
			   this->pnlAddMedicine->Controls->Add(this->lblHSNCap);
			   this->pnlAddMedicine->Controls->Add(this->txtHSN);
			   this->pnlAddMedicine->Controls->Add(this->lblRecentMedTitle);
			   this->pnlAddMedicine->Controls->Add(this->dgvRecentMedicines);
			   this->pnlAddMedicine->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->pnlAddMedicine->Location = System::Drawing::Point(200, 98);
			   this->pnlAddMedicine->Name = L"pnlAddMedicine";
			   this->pnlAddMedicine->Size = System::Drawing::Size(982, 770);
			   this->pnlAddMedicine->TabIndex = 7;
			   this->pnlAddMedicine->Visible = false;
			   // 
			   // label14
			   // 
			   this->label14->AutoSize = true;
			   this->label14->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
			   this->label14->ForeColor = System::Drawing::Color::DimGray;
			   this->label14->Location = System::Drawing::Point(322, 60);
			   this->label14->Name = L"label14";
			   this->label14->Size = System::Drawing::Size(459, 22);
			   this->label14->TabIndex = 13;
			   this->label14->Text = L"* Required fields. Quantity is added later via Purchase Orders (batches).";
			   // 
			   // label13
			   // 
			   this->label13->AutoSize = true;
			   this->label13->BackColor = System::Drawing::Color::WhiteSmoke;
			   this->label13->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold));
			   this->label13->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->label13->Location = System::Drawing::Point(322, 20);
			   this->label13->Name = L"label13";
			   this->label13->Size = System::Drawing::Size(338, 32);
			   this->label13->TabIndex = 11;
			   this->label13->Text = L"Add New Medicine";
			   // 
			   // lblMedIDCap / txtMedicineID
			   // 
			   this->lblMedIDCap->AutoSize = true;
			   this->lblMedIDCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblMedIDCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblMedIDCap->Location = System::Drawing::Point(40, 100);
			   this->lblMedIDCap->Name = L"lblMedIDCap";
			   this->lblMedIDCap->Size = System::Drawing::Size(90, 18);
			   this->lblMedIDCap->TabIndex = 0;
			   this->lblMedIDCap->Text = L"Medicine ID *";
			   this->txtMedicineID->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtMedicineID->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtMedicineID->Location = System::Drawing::Point(40, 120);
			   this->txtMedicineID->Name = L"txtMedicineID";
			   this->txtMedicineID->Size = System::Drawing::Size(280, 28);
			   this->txtMedicineID->TabIndex = 1;
			   // 
			   // lblMedNameCap / txtMedName
			   // 
			   this->lblMedNameCap->AutoSize = true;
			   this->lblMedNameCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblMedNameCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblMedNameCap->Location = System::Drawing::Point(360, 100);
			   this->lblMedNameCap->Name = L"lblMedNameCap";
			   this->lblMedNameCap->Size = System::Drawing::Size(120, 18);
			   this->lblMedNameCap->TabIndex = 2;
			   this->lblMedNameCap->Text = L"Medicine Name *";
			   this->txtMedName->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtMedName->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtMedName->Location = System::Drawing::Point(360, 120);
			   this->txtMedName->Name = L"txtMedName";
			   this->txtMedName->Size = System::Drawing::Size(280, 28);
			   this->txtMedName->TabIndex = 3;
			   // 
			   // lblGenericNameCap / txtGenericName
			   // 
			   this->lblGenericNameCap->AutoSize = true;
			   this->lblGenericNameCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblGenericNameCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblGenericNameCap->Location = System::Drawing::Point(680, 100);
			   this->lblGenericNameCap->Name = L"lblGenericNameCap";
			   this->lblGenericNameCap->Size = System::Drawing::Size(100, 18);
			   this->lblGenericNameCap->TabIndex = 4;
			   this->lblGenericNameCap->Text = L"Generic Name";
			   this->txtGenericName->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtGenericName->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtGenericName->Location = System::Drawing::Point(680, 120);
			   this->txtGenericName->Name = L"txtGenericName";
			   this->txtGenericName->Size = System::Drawing::Size(280, 28);
			   this->txtGenericName->TabIndex = 5;
			   // 
			   // lblBrandCap / txtBrand
			   // 
			   this->lblBrandCap->AutoSize = true;
			   this->lblBrandCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblBrandCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblBrandCap->Location = System::Drawing::Point(40, 165);
			   this->lblBrandCap->Name = L"lblBrandCap";
			   this->lblBrandCap->Size = System::Drawing::Size(50, 18);
			   this->lblBrandCap->TabIndex = 6;
			   this->lblBrandCap->Text = L"Brand";
			   this->txtBrand->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtBrand->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtBrand->Location = System::Drawing::Point(40, 185);
			   this->txtBrand->Name = L"txtBrand";
			   this->txtBrand->Size = System::Drawing::Size(280, 28);
			   this->txtBrand->TabIndex = 7;
			   // 
			   // lblCategoryCap / txtCategory
			   // 
			   this->lblCategoryCap->AutoSize = true;
			   this->lblCategoryCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblCategoryCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblCategoryCap->Location = System::Drawing::Point(360, 165);
			   this->lblCategoryCap->Name = L"lblCategoryCap";
			   this->lblCategoryCap->Size = System::Drawing::Size(65, 18);
			   this->lblCategoryCap->TabIndex = 8;
			   this->lblCategoryCap->Text = L"Category";
			   this->txtCategory->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtCategory->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtCategory->Location = System::Drawing::Point(360, 185);
			   this->txtCategory->Name = L"txtCategory";
			   this->txtCategory->Size = System::Drawing::Size(280, 28);
			   this->txtCategory->TabIndex = 9;
			   // 
			   // lblManufacturerCap / txtManufacturer
			   // 
			   this->lblManufacturerCap->AutoSize = true;
			   this->lblManufacturerCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblManufacturerCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblManufacturerCap->Location = System::Drawing::Point(680, 165);
			   this->lblManufacturerCap->Name = L"lblManufacturerCap";
			   this->lblManufacturerCap->Size = System::Drawing::Size(90, 18);
			   this->lblManufacturerCap->TabIndex = 10;
			   this->lblManufacturerCap->Text = L"Manufacturer";
			   this->txtManufacturer->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtManufacturer->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtManufacturer->Location = System::Drawing::Point(680, 185);
			   this->txtManufacturer->Name = L"txtManufacturer";
			   this->txtManufacturer->Size = System::Drawing::Size(280, 28);
			   this->txtManufacturer->TabIndex = 11;
			   // 
			   // lblActiveIngredientCap / txtActiveIngredient
			   // 
			   this->lblActiveIngredientCap->AutoSize = true;
			   this->lblActiveIngredientCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblActiveIngredientCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblActiveIngredientCap->Location = System::Drawing::Point(40, 230);
			   this->lblActiveIngredientCap->Name = L"lblActiveIngredientCap";
			   this->lblActiveIngredientCap->Size = System::Drawing::Size(110, 18);
			   this->lblActiveIngredientCap->TabIndex = 12;
			   this->lblActiveIngredientCap->Text = L"Active Ingredient";
			   this->txtActiveIngredient->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtActiveIngredient->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtActiveIngredient->Location = System::Drawing::Point(40, 250);
			   this->txtActiveIngredient->Name = L"txtActiveIngredient";
			   this->txtActiveIngredient->Size = System::Drawing::Size(280, 28);
			   this->txtActiveIngredient->TabIndex = 13;
			   // 
			   // lblSellingPriceCap / txtSellingPrice
			   // 
			   this->lblSellingPriceCap->AutoSize = true;
			   this->lblSellingPriceCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblSellingPriceCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblSellingPriceCap->Location = System::Drawing::Point(360, 230);
			   this->lblSellingPriceCap->Name = L"lblSellingPriceCap";
			   this->lblSellingPriceCap->Size = System::Drawing::Size(105, 18);
			   this->lblSellingPriceCap->TabIndex = 14;
			   this->lblSellingPriceCap->Text = L"Selling Price *";
			   this->txtSellingPrice->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtSellingPrice->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtSellingPrice->Location = System::Drawing::Point(360, 250);
			   this->txtSellingPrice->Name = L"txtSellingPrice";
			   this->txtSellingPrice->Size = System::Drawing::Size(280, 28);
			   this->txtSellingPrice->TabIndex = 15;
			   // 
			   // lblMRPCap / txtMRP
			   // 
			   this->lblMRPCap->AutoSize = true;
			   this->lblMRPCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblMRPCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblMRPCap->Location = System::Drawing::Point(680, 230);
			   this->lblMRPCap->Name = L"lblMRPCap";
			   this->lblMRPCap->Size = System::Drawing::Size(40, 18);
			   this->lblMRPCap->TabIndex = 16;
			   this->lblMRPCap->Text = L"MRP";
			   this->txtMRP->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtMRP->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtMRP->Location = System::Drawing::Point(680, 250);
			   this->txtMRP->Name = L"txtMRP";
			   this->txtMRP->Size = System::Drawing::Size(280, 28);
			   this->txtMRP->TabIndex = 17;
			   // 
			   // lblGSTCap / txtGST
			   // 
			   this->lblGSTCap->AutoSize = true;
			   this->lblGSTCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblGSTCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblGSTCap->Location = System::Drawing::Point(40, 295);
			   this->lblGSTCap->Name = L"lblGSTCap";
			   this->lblGSTCap->Size = System::Drawing::Size(50, 18);
			   this->lblGSTCap->TabIndex = 18;
			   this->lblGSTCap->Text = L"GST %";
			   this->txtGST->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtGST->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtGST->Location = System::Drawing::Point(40, 315);
			   this->txtGST->Name = L"txtGST";
			   this->txtGST->Size = System::Drawing::Size(280, 28);
			   this->txtGST->TabIndex = 19;
			   // 
			   // lblMinStockCap / txtMinStock
			   // 
			   this->lblMinStockCap->AutoSize = true;
			   this->lblMinStockCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblMinStockCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblMinStockCap->Location = System::Drawing::Point(360, 295);
			   this->lblMinStockCap->Name = L"lblMinStockCap";
			   this->lblMinStockCap->Size = System::Drawing::Size(150, 18);
			   this->lblMinStockCap->TabIndex = 20;
			   this->lblMinStockCap->Text = L"Min Stock (default 10)";
			   this->txtMinStock->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtMinStock->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtMinStock->Location = System::Drawing::Point(360, 315);
			   this->txtMinStock->Name = L"txtMinStock";
			   this->txtMinStock->Size = System::Drawing::Size(280, 28);
			   this->txtMinStock->TabIndex = 21;
			   // 
			   // lblMedSupplierCap / cmbMedSupplier
			   // 
			   this->lblMedSupplierCap->AutoSize = true;
			   this->lblMedSupplierCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblMedSupplierCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblMedSupplierCap->Location = System::Drawing::Point(680, 295);
			   this->lblMedSupplierCap->Name = L"lblMedSupplierCap";
			   this->lblMedSupplierCap->Size = System::Drawing::Size(65, 18);
			   this->lblMedSupplierCap->TabIndex = 22;
			   this->lblMedSupplierCap->Text = L"Supplier";
			   this->cmbMedSupplier->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			   this->cmbMedSupplier->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->cmbMedSupplier->FormattingEnabled = true;
			   this->cmbMedSupplier->Location = System::Drawing::Point(680, 315);
			   this->cmbMedSupplier->Name = L"cmbMedSupplier";
			   this->cmbMedSupplier->Size = System::Drawing::Size(280, 29);
			   this->cmbMedSupplier->TabIndex = 23;
			   // 
			   // lblRackLocationCap / txtRackLocation
			   // 
			   this->lblRackLocationCap->AutoSize = true;
			   this->lblRackLocationCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblRackLocationCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblRackLocationCap->Location = System::Drawing::Point(40, 360);
			   this->lblRackLocationCap->Name = L"lblRackLocationCap";
			   this->lblRackLocationCap->Size = System::Drawing::Size(90, 18);
			   this->lblRackLocationCap->TabIndex = 24;
			   this->lblRackLocationCap->Text = L"Rack/Location";
			   this->txtRackLocation->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtRackLocation->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtRackLocation->Location = System::Drawing::Point(40, 380);
			   this->txtRackLocation->Name = L"txtRackLocation";
			   this->txtRackLocation->Size = System::Drawing::Size(280, 28);
			   this->txtRackLocation->TabIndex = 25;
			   // 
			   // lblBarcodeCap / txtBarcode
			   // 
			   this->lblBarcodeCap->AutoSize = true;
			   this->lblBarcodeCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblBarcodeCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblBarcodeCap->Location = System::Drawing::Point(360, 360);
			   this->lblBarcodeCap->Name = L"lblBarcodeCap";
			   this->lblBarcodeCap->Size = System::Drawing::Size(60, 18);
			   this->lblBarcodeCap->TabIndex = 26;
			   this->lblBarcodeCap->Text = L"Barcode";
			   this->txtBarcode->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtBarcode->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtBarcode->Location = System::Drawing::Point(360, 380);
			   this->txtBarcode->Name = L"txtBarcode";
			   this->txtBarcode->Size = System::Drawing::Size(280, 28);
			   this->txtBarcode->TabIndex = 27;
			   // 
			   // lblHSNCap / txtHSN
			   // 
			   this->lblHSNCap->AutoSize = true;
			   this->lblHSNCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblHSNCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblHSNCap->Location = System::Drawing::Point(680, 360);
			   this->lblHSNCap->Name = L"lblHSNCap";
			   this->lblHSNCap->Size = System::Drawing::Size(70, 18);
			   this->lblHSNCap->TabIndex = 28;
			   this->lblHSNCap->Text = L"HSN Code";
			   this->txtHSN->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtHSN->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtHSN->Location = System::Drawing::Point(680, 380);
			   this->txtHSN->Name = L"txtHSN";
			   this->txtHSN->Size = System::Drawing::Size(280, 28);
			   this->txtHSN->TabIndex = 29;
			   // 
			   // button5
			   // 
			   this->button5->BackColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->button5->Cursor = System::Windows::Forms::Cursors::Hand;
			   this->button5->FlatAppearance->BorderSize = 0;
			   this->button5->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->button5->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->button5->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13, System::Drawing::FontStyle::Bold));
			   this->button5->ForeColor = System::Drawing::Color::White;
			   this->button5->Location = System::Drawing::Point(391, 440);
			   this->button5->Name = L"button5";
			   this->button5->Size = System::Drawing::Size(200, 48);
			   this->button5->TabIndex = 30;
			   this->button5->Text = L"Save Medicine";
			   this->button5->UseVisualStyleBackColor = false;
			   this->button5->Click += gcnew System::EventHandler(this, &Dashboard::button5_Click);
			   // 
			   // lblRecentMedTitle
			   // 
			   this->lblRecentMedTitle->AutoSize = true;
			   this->lblRecentMedTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 13, System::Drawing::FontStyle::Bold));
			   this->lblRecentMedTitle->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblRecentMedTitle->Location = System::Drawing::Point(316, 505);
			   this->lblRecentMedTitle->Name = L"lblRecentMedTitle";
			   this->lblRecentMedTitle->Size = System::Drawing::Size(350, 29);
			   this->lblRecentMedTitle->TabIndex = 31;
			   this->lblRecentMedTitle->Text = L"Recently Added Medicines";
			   // 
			   // dgvRecentMedicines
			   // 
			   this->dgvRecentMedicines->BackgroundColor = System::Drawing::Color::WhiteSmoke;
			   this->dgvRecentMedicines->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dgvRecentMedicines->GridColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->dgvRecentMedicines->Location = System::Drawing::Point(141, 540);
			   this->dgvRecentMedicines->Name = L"dgvRecentMedicines";
			   this->dgvRecentMedicines->ReadOnly = true;
			   this->dgvRecentMedicines->RowHeadersWidth = 40;
			   this->dgvRecentMedicines->RowTemplate->Height = 28;
			   this->dgvRecentMedicines->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dgvRecentMedicines->Size = System::Drawing::Size(700, 200);
			   this->dgvRecentMedicines->TabIndex = 32;
			   // 
			   // panelManageMedicines
			   // 
			   this->panelManageMedicines->BackColor = System::Drawing::Color::WhiteSmoke;
			   this->panelManageMedicines->Controls->Add(this->txtSearch);
			   this->panelManageMedicines->Controls->Add(this->button7);
			   this->panelManageMedicines->Controls->Add(this->button6);
			   this->panelManageMedicines->Controls->Add(this->dataGridView1);
			   this->panelManageMedicines->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->panelManageMedicines->Location = System::Drawing::Point(200, 98);
			   this->panelManageMedicines->Name = L"panelManageMedicines";
			   this->panelManageMedicines->Size = System::Drawing::Size(982, 770);
			   this->panelManageMedicines->TabIndex = 14;
			   this->panelManageMedicines->Visible = false;
			   // 
			   // txtSearch
			   // 
			   this->txtSearch->BackColor = System::Drawing::Color::FromArgb(232, 240, 248);
			   this->txtSearch->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			   this->txtSearch->ForeColor = System::Drawing::Color::Gray;
			   this->txtSearch->Location = System::Drawing::Point(22, 20);
			   this->txtSearch->Name = L"txtSearch";
			   this->txtSearch->Size = System::Drawing::Size(354, 30);
			   this->txtSearch->TabIndex = 14;
			   this->txtSearch->Text = L"Search by Name or ID";
			   this->txtSearch->TextChanged += gcnew System::EventHandler(this, &Dashboard::textBox6_TextChanged);
			   this->txtSearch->Enter += gcnew System::EventHandler(this, &Dashboard::txtSearch_Enter);
			   this->txtSearch->Leave += gcnew System::EventHandler(this, &Dashboard::txtSearch_Leave);
			   // 
			   // button7
			   // 
			   this->button7->BackColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->button7->FlatAppearance->BorderSize = 0;
			   this->button7->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->button7->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->button7->ForeColor = System::Drawing::Color::White;
			   this->button7->Location = System::Drawing::Point(633, 55);
			   this->button7->Name = L"button7";
			   this->button7->Size = System::Drawing::Size(161, 50);
			   this->button7->TabIndex = 2;
			   this->button7->Text = L"Update";
			   this->button7->UseVisualStyleBackColor = false;
			   this->button7->Click += gcnew System::EventHandler(this, &Dashboard::button7_Click);
			   // 
			   // button6
			   // 
			   this->button6->BackColor = System::Drawing::Color::FromArgb(163, 45, 45);
			   this->button6->FlatAppearance->BorderSize = 0;
			   this->button6->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->button6->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->button6->ForeColor = System::Drawing::Color::White;
			   this->button6->Location = System::Drawing::Point(226, 55);
			   this->button6->Name = L"button6";
			   this->button6->Size = System::Drawing::Size(168, 50);
			   this->button6->TabIndex = 1;
			   this->button6->Text = L"Delete";
			   this->button6->UseVisualStyleBackColor = false;
			   this->button6->Click += gcnew System::EventHandler(this, &Dashboard::button6_Click);
			   // 
			   // dataGridView1
			   // 
			   this->dataGridView1->BackgroundColor = System::Drawing::Color::WhiteSmoke;
			   this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dataGridView1->Dock = System::Windows::Forms::DockStyle::Bottom;
			   this->dataGridView1->GridColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->dataGridView1->Location = System::Drawing::Point(0, 120);
			   this->dataGridView1->Name = L"dataGridView1";
			   this->dataGridView1->RowHeadersWidth = 62;
			   this->dataGridView1->RowTemplate->Height = 28;
			   this->dataGridView1->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dataGridView1->Size = System::Drawing::Size(982, 650);
			   this->dataGridView1->TabIndex = 0;
			   this->dataGridView1->CellContentClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &Dashboard::dataGridView1_CellContentClick_1);
			   // 
			   // panelSales
			   // 
			   this->panelSales->BackColor = System::Drawing::Color::WhiteSmoke;
			   this->panelSales->Controls->Add(this->lblSalesTitle);
			   this->panelSales->Controls->Add(this->txtSaleMedID);
			   this->panelSales->Controls->Add(this->txtSaleQty);
			   this->panelSales->Controls->Add(this->txtStaffName);
			   this->panelSales->Controls->Add(this->cmbPaymentMethod);
			   this->panelSales->Controls->Add(this->btnSell);
			   this->panelSales->Controls->Add(this->lblSaleResult);
			   this->panelSales->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->panelSales->Location = System::Drawing::Point(200, 98);
			   this->panelSales->Name = L"panelSales";
			   this->panelSales->Size = System::Drawing::Size(982, 770);
			   this->panelSales->TabIndex = 15;
			   this->panelSales->Visible = false;
			   // 
			   // lblSalesTitle
			   // 
			   this->lblSalesTitle->AutoSize = true;
			   this->lblSalesTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold));
			   this->lblSalesTitle->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblSalesTitle->Location = System::Drawing::Point(21, 20);
			   this->lblSalesTitle->Name = L"lblSalesTitle";
			   this->lblSalesTitle->Size = System::Drawing::Size(294, 48);
			   this->lblSalesTitle->TabIndex = 0;
			   this->lblSalesTitle->Text = L"Sales and Billing";
			   // 
			   // txtSaleMedID
			   // 
			   this->txtSaleMedID->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtSaleMedID->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14));
			   this->txtSaleMedID->ForeColor = System::Drawing::Color::Gray;
			   this->txtSaleMedID->Location = System::Drawing::Point(280, 100);
			   this->txtSaleMedID->Name = L"txtSaleMedID";
			   this->txtSaleMedID->Size = System::Drawing::Size(250, 39);
			   this->txtSaleMedID->TabIndex = 1;
			   this->txtSaleMedID->Text = L"Medicine ID";
			   this->txtSaleMedID->Enter += gcnew System::EventHandler(this, &Dashboard::txtSaleMedID_Enter);
			   this->txtSaleMedID->Leave += gcnew System::EventHandler(this, &Dashboard::txtSaleMedID_Leave);
			   // 
			   // txtSaleQty
			   // 
			   this->txtSaleQty->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtSaleQty->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14));
			   this->txtSaleQty->ForeColor = System::Drawing::Color::Gray;
			   this->txtSaleQty->Location = System::Drawing::Point(280, 160);
			   this->txtSaleQty->Name = L"txtSaleQty";
			   this->txtSaleQty->Size = System::Drawing::Size(250, 39);
			   this->txtSaleQty->TabIndex = 2;
			   this->txtSaleQty->Text = L"Quantity";
			   this->txtSaleQty->Enter += gcnew System::EventHandler(this, &Dashboard::txtSaleQty_Enter);
			   this->txtSaleQty->Leave += gcnew System::EventHandler(this, &Dashboard::txtSaleQty_Leave);
			   // 
			   // txtStaffName
			   // 
			   this->txtStaffName->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtStaffName->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14));
			   this->txtStaffName->ForeColor = System::Drawing::Color::Gray;
			   this->txtStaffName->Location = System::Drawing::Point(280, 220);
			   this->txtStaffName->Name = L"txtStaffName";
			   this->txtStaffName->Size = System::Drawing::Size(250, 39);
			   this->txtStaffName->TabIndex = 3;
			   this->txtStaffName->Text = L"Staff Name";
			   this->txtStaffName->Enter += gcnew System::EventHandler(this, &Dashboard::txtStaffName_Enter);
			   this->txtStaffName->Leave += gcnew System::EventHandler(this, &Dashboard::txtStaffName_Leave);
			   // 
			   // cmbPaymentMethod
			   // 
			   this->cmbPaymentMethod->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			   this->cmbPaymentMethod->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12));
			   this->cmbPaymentMethod->FormattingEnabled = true;
			   this->cmbPaymentMethod->Items->Add(L"Cash");
			   this->cmbPaymentMethod->Items->Add(L"UPI");
			   this->cmbPaymentMethod->Items->Add(L"Card");
			   this->cmbPaymentMethod->Location = System::Drawing::Point(280, 280);
			   this->cmbPaymentMethod->Name = L"cmbPaymentMethod";
			   this->cmbPaymentMethod->Size = System::Drawing::Size(250, 33);
			   this->cmbPaymentMethod->TabIndex = 6;
			   this->cmbPaymentMethod->SelectedIndex = 0;
			   // 
			   // btnSell
			   // 
			   this->btnSell->BackColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->btnSell->Cursor = System::Windows::Forms::Cursors::Hand;
			   this->btnSell->FlatAppearance->BorderSize = 0;
			   this->btnSell->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->btnSell->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnSell->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14));
			   this->btnSell->ForeColor = System::Drawing::Color::White;
			   this->btnSell->Location = System::Drawing::Point(280, 330);
			   this->btnSell->Name = L"btnSell";
			   this->btnSell->Size = System::Drawing::Size(250, 50);
			   this->btnSell->TabIndex = 4;
			   this->btnSell->Text = L"Confirm Sale";
			   this->btnSell->UseVisualStyleBackColor = false;
			   this->btnSell->Click += gcnew System::EventHandler(this, &Dashboard::btnSell_Click);
			   // 
			   // lblSaleResult
			   // 
			   this->lblSaleResult->AutoSize = true;
			   this->lblSaleResult->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12));
			   this->lblSaleResult->ForeColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->lblSaleResult->Location = System::Drawing::Point(280, 400);
			   this->lblSaleResult->Name = L"lblSaleResult";
			   this->lblSaleResult->Size = System::Drawing::Size(0, 29);
			   this->lblSaleResult->TabIndex = 5;
			   // 
			   // panelSalesReport
			   // 
			   this->panelSalesReport->BackColor = System::Drawing::Color::WhiteSmoke;
			   this->panelSalesReport->Controls->Add(this->lblReportTitle);
			   this->panelSalesReport->Controls->Add(this->lblTotalSales);
			   this->panelSalesReport->Controls->Add(this->lblTotalRevenue);
			   this->panelSalesReport->Controls->Add(this->lblTotalProfit);
			   this->panelSalesReport->Controls->Add(this->btnRefreshReport);
			   this->panelSalesReport->Controls->Add(this->dgvSalesReport);
			   this->panelSalesReport->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->panelSalesReport->Location = System::Drawing::Point(200, 98);
			   this->panelSalesReport->Name = L"panelSalesReport";
			   this->panelSalesReport->Size = System::Drawing::Size(982, 770);
			   this->panelSalesReport->TabIndex = 16;
			   this->panelSalesReport->Visible = false;
			   // 
			   // lblReportTitle
			   // 
			   this->lblReportTitle->AutoSize = true;
			   this->lblReportTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold));
			   this->lblReportTitle->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblReportTitle->Location = System::Drawing::Point(21, 20);
			   this->lblReportTitle->Name = L"lblReportTitle";
			   this->lblReportTitle->Size = System::Drawing::Size(229, 48);
			   this->lblReportTitle->TabIndex = 0;
			   this->lblReportTitle->Text = L"Sales Report";
			   // 
			   // lblTotalSales
			   // 
			   this->lblTotalSales->AutoSize = true;
			   this->lblTotalSales->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13, System::Drawing::FontStyle::Bold));
			   this->lblTotalSales->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblTotalSales->Location = System::Drawing::Point(30, 80);
			   this->lblTotalSales->Name = L"lblTotalSales";
			   this->lblTotalSales->Size = System::Drawing::Size(250, 30);
			   this->lblTotalSales->TabIndex = 1;
			   this->lblTotalSales->Text = L"Total Sales: 0 units";
			   // 
			   // lblTotalRevenue
			   // 
			   this->lblTotalRevenue->AutoSize = true;
			   this->lblTotalRevenue->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13, System::Drawing::FontStyle::Bold));
			   this->lblTotalRevenue->ForeColor = System::Drawing::Color::FromArgb(66, 133, 199);
			   this->lblTotalRevenue->Location = System::Drawing::Point(30, 115);
			   this->lblTotalRevenue->Name = L"lblTotalRevenue";
			   this->lblTotalRevenue->Size = System::Drawing::Size(276, 30);
			   this->lblTotalRevenue->TabIndex = 2;
			   this->lblTotalRevenue->Text = L"Total Revenue: \u20B90.00";
			   // 
			   // lblTotalProfit
			   // 
			   this->lblTotalProfit->AutoSize = true;
			   this->lblTotalProfit->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13, System::Drawing::FontStyle::Bold));
			   this->lblTotalProfit->ForeColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->lblTotalProfit->Location = System::Drawing::Point(30, 150);
			   this->lblTotalProfit->Name = L"lblTotalProfit";
			   this->lblTotalProfit->Size = System::Drawing::Size(273, 30);
			   this->lblTotalProfit->TabIndex = 3;
			   this->lblTotalProfit->Text = L"Total Transactions: 0";
			   // 
			   // btnRefreshReport
			   // 
			   this->btnRefreshReport->BackColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->btnRefreshReport->FlatAppearance->BorderSize = 0;
			   this->btnRefreshReport->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnRefreshReport->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->btnRefreshReport->ForeColor = System::Drawing::Color::White;
			   this->btnRefreshReport->Location = System::Drawing::Point(800, 80);
			   this->btnRefreshReport->Name = L"btnRefreshReport";
			   this->btnRefreshReport->Size = System::Drawing::Size(150, 45);
			   this->btnRefreshReport->TabIndex = 4;
			   this->btnRefreshReport->Text = L"Refresh";
			   this->btnRefreshReport->UseVisualStyleBackColor = false;
			   this->btnRefreshReport->Click += gcnew System::EventHandler(this, &Dashboard::btnRefreshReport_Click);
			   // 
			   // dgvSalesReport
			   // 
			   this->dgvSalesReport->BackgroundColor = System::Drawing::Color::WhiteSmoke;
			   this->dgvSalesReport->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dgvSalesReport->Dock = System::Windows::Forms::DockStyle::Bottom;
			   this->dgvSalesReport->GridColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->dgvSalesReport->Location = System::Drawing::Point(0, 220);
			   this->dgvSalesReport->Name = L"dgvSalesReport";
			   this->dgvSalesReport->ReadOnly = true;
			   this->dgvSalesReport->RowHeadersWidth = 62;
			   this->dgvSalesReport->RowTemplate->Height = 28;
			   this->dgvSalesReport->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dgvSalesReport->Size = System::Drawing::Size(982, 550);
			   this->dgvSalesReport->TabIndex = 5;
			   // 
			   // panelSuppliers
			   // 
			   this->panelSuppliers->BackColor = System::Drawing::Color::WhiteSmoke;
			   this->panelSuppliers->Controls->Add(this->lblSuppliersTitle);
			   this->panelSuppliers->Controls->Add(this->lblSNameCap);
			   this->panelSuppliers->Controls->Add(this->txtSupplierName);
			   this->panelSuppliers->Controls->Add(this->lblSPhoneCap);
			   this->panelSuppliers->Controls->Add(this->txtSupplierPhone);
			   this->panelSuppliers->Controls->Add(this->lblSAddressCap);
			   this->panelSuppliers->Controls->Add(this->txtSupplierAddress);
			   this->panelSuppliers->Controls->Add(this->lblSCompanyCap);
			   this->panelSuppliers->Controls->Add(this->txtSupplierCompany);
			   this->panelSuppliers->Controls->Add(this->lblSEmailCap);
			   this->panelSuppliers->Controls->Add(this->txtSupplierEmail);
			   this->panelSuppliers->Controls->Add(this->lblSGSTINCap);
			   this->panelSuppliers->Controls->Add(this->txtSupplierGSTIN);
			   this->panelSuppliers->Controls->Add(this->lblSBalanceCap);
			   this->panelSuppliers->Controls->Add(this->txtSupplierBalance);
			   this->panelSuppliers->Controls->Add(this->btnSaveSupplier);
			   this->panelSuppliers->Controls->Add(this->btnDeleteSupplier);
			   this->panelSuppliers->Controls->Add(this->dgvSuppliers);
			   this->panelSuppliers->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->panelSuppliers->Location = System::Drawing::Point(200, 98);
			   this->panelSuppliers->Name = L"panelSuppliers";
			   this->panelSuppliers->Size = System::Drawing::Size(982, 770);
			   this->panelSuppliers->TabIndex = 17;
			   this->panelSuppliers->Visible = false;
			   // 
			   // lblSuppliersTitle
			   // 
			   this->lblSuppliersTitle->AutoSize = true;
			   this->lblSuppliersTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold));
			   this->lblSuppliersTitle->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblSuppliersTitle->Location = System::Drawing::Point(21, 20);
			   this->lblSuppliersTitle->Name = L"lblSuppliersTitle";
			   this->lblSuppliersTitle->Size = System::Drawing::Size(175, 48);
			   this->lblSuppliersTitle->TabIndex = 0;
			   this->lblSuppliersTitle->Text = L"Suppliers";
			   // 
			   // lblSNameCap / txtSupplierName
			   // 
			   this->lblSNameCap->AutoSize = true;
			   this->lblSNameCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblSNameCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblSNameCap->Location = System::Drawing::Point(50, 70);
			   this->lblSNameCap->Name = L"lblSNameCap";
			   this->lblSNameCap->Size = System::Drawing::Size(100, 18);
			   this->lblSNameCap->TabIndex = 1;
			   this->lblSNameCap->Text = L"Supplier Name *";
			   this->txtSupplierName->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtSupplierName->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtSupplierName->Location = System::Drawing::Point(50, 90);
			   this->txtSupplierName->Name = L"txtSupplierName";
			   this->txtSupplierName->Size = System::Drawing::Size(210, 28);
			   this->txtSupplierName->TabIndex = 2;
			   // 
			   // lblSPhoneCap / txtSupplierPhone
			   // 
			   this->lblSPhoneCap->AutoSize = true;
			   this->lblSPhoneCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblSPhoneCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblSPhoneCap->Location = System::Drawing::Point(280, 70);
			   this->lblSPhoneCap->Name = L"lblSPhoneCap";
			   this->lblSPhoneCap->Size = System::Drawing::Size(130, 18);
			   this->lblSPhoneCap->TabIndex = 3;
			   this->lblSPhoneCap->Text = L"Phone (10 digits) *";
			   this->txtSupplierPhone->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtSupplierPhone->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtSupplierPhone->Location = System::Drawing::Point(280, 90);
			   this->txtSupplierPhone->Name = L"txtSupplierPhone";
			   this->txtSupplierPhone->Size = System::Drawing::Size(210, 28);
			   this->txtSupplierPhone->TabIndex = 4;
			   // 
			   // lblSAddressCap / txtSupplierAddress
			   // 
			   this->lblSAddressCap->AutoSize = true;
			   this->lblSAddressCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblSAddressCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblSAddressCap->Location = System::Drawing::Point(510, 70);
			   this->lblSAddressCap->Name = L"lblSAddressCap";
			   this->lblSAddressCap->Size = System::Drawing::Size(80, 18);
			   this->lblSAddressCap->TabIndex = 5;
			   this->lblSAddressCap->Text = L"Address *";
			   this->txtSupplierAddress->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtSupplierAddress->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtSupplierAddress->Location = System::Drawing::Point(510, 90);
			   this->txtSupplierAddress->Name = L"txtSupplierAddress";
			   this->txtSupplierAddress->Size = System::Drawing::Size(210, 28);
			   this->txtSupplierAddress->TabIndex = 6;
			   // 
			   // lblSCompanyCap / txtSupplierCompany
			   // 
			   this->lblSCompanyCap->AutoSize = true;
			   this->lblSCompanyCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblSCompanyCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblSCompanyCap->Location = System::Drawing::Point(740, 70);
			   this->lblSCompanyCap->Name = L"lblSCompanyCap";
			   this->lblSCompanyCap->Size = System::Drawing::Size(65, 18);
			   this->lblSCompanyCap->TabIndex = 7;
			   this->lblSCompanyCap->Text = L"Company";
			   this->txtSupplierCompany->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtSupplierCompany->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtSupplierCompany->Location = System::Drawing::Point(740, 90);
			   this->txtSupplierCompany->Name = L"txtSupplierCompany";
			   this->txtSupplierCompany->Size = System::Drawing::Size(200, 28);
			   this->txtSupplierCompany->TabIndex = 8;
			   // 
			   // lblSEmailCap / txtSupplierEmail
			   // 
			   this->lblSEmailCap->AutoSize = true;
			   this->lblSEmailCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblSEmailCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblSEmailCap->Location = System::Drawing::Point(50, 135);
			   this->lblSEmailCap->Name = L"lblSEmailCap";
			   this->lblSEmailCap->Size = System::Drawing::Size(45, 18);
			   this->lblSEmailCap->TabIndex = 9;
			   this->lblSEmailCap->Text = L"Email";
			   this->txtSupplierEmail->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtSupplierEmail->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtSupplierEmail->Location = System::Drawing::Point(50, 155);
			   this->txtSupplierEmail->Name = L"txtSupplierEmail";
			   this->txtSupplierEmail->Size = System::Drawing::Size(210, 28);
			   this->txtSupplierEmail->TabIndex = 10;
			   // 
			   // lblSGSTINCap / txtSupplierGSTIN
			   // 
			   this->lblSGSTINCap->AutoSize = true;
			   this->lblSGSTINCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblSGSTINCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblSGSTINCap->Location = System::Drawing::Point(280, 135);
			   this->lblSGSTINCap->Name = L"lblSGSTINCap";
			   this->lblSGSTINCap->Size = System::Drawing::Size(50, 18);
			   this->lblSGSTINCap->TabIndex = 11;
			   this->lblSGSTINCap->Text = L"GSTIN";
			   this->txtSupplierGSTIN->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtSupplierGSTIN->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtSupplierGSTIN->Location = System::Drawing::Point(280, 155);
			   this->txtSupplierGSTIN->Name = L"txtSupplierGSTIN";
			   this->txtSupplierGSTIN->Size = System::Drawing::Size(210, 28);
			   this->txtSupplierGSTIN->TabIndex = 12;
			   // 
			   // lblSBalanceCap / txtSupplierBalance
			   // 
			   this->lblSBalanceCap->AutoSize = true;
			   this->lblSBalanceCap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			   this->lblSBalanceCap->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblSBalanceCap->Location = System::Drawing::Point(510, 135);
			   this->lblSBalanceCap->Name = L"lblSBalanceCap";
			   this->lblSBalanceCap->Size = System::Drawing::Size(110, 18);
			   this->lblSBalanceCap->TabIndex = 13;
			   this->lblSBalanceCap->Text = L"Opening Balance";
			   this->txtSupplierBalance->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtSupplierBalance->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->txtSupplierBalance->Location = System::Drawing::Point(510, 155);
			   this->txtSupplierBalance->Name = L"txtSupplierBalance";
			   this->txtSupplierBalance->Size = System::Drawing::Size(210, 28);
			   this->txtSupplierBalance->TabIndex = 14;
			   // 
			   // btnSaveSupplier
			   // 
			   this->btnSaveSupplier->BackColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->btnSaveSupplier->FlatAppearance->BorderSize = 0;
			   this->btnSaveSupplier->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnSaveSupplier->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12));
			   this->btnSaveSupplier->ForeColor = System::Drawing::Color::White;
			   this->btnSaveSupplier->Location = System::Drawing::Point(50, 205);
			   this->btnSaveSupplier->Name = L"btnSaveSupplier";
			   this->btnSaveSupplier->Size = System::Drawing::Size(150, 35);
			   this->btnSaveSupplier->TabIndex = 15;
			   this->btnSaveSupplier->Text = L"Add Supplier";
			   this->btnSaveSupplier->UseVisualStyleBackColor = false;
			   this->btnSaveSupplier->Click += gcnew System::EventHandler(this, &Dashboard::btnSaveSupplier_Click);
			   // 
			   // btnDeleteSupplier
			   // 
			   this->btnDeleteSupplier->BackColor = System::Drawing::Color::FromArgb(163, 45, 45);
			   this->btnDeleteSupplier->FlatAppearance->BorderSize = 0;
			   this->btnDeleteSupplier->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnDeleteSupplier->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12));
			   this->btnDeleteSupplier->ForeColor = System::Drawing::Color::White;
			   this->btnDeleteSupplier->Location = System::Drawing::Point(220, 205);
			   this->btnDeleteSupplier->Name = L"btnDeleteSupplier";
			   this->btnDeleteSupplier->Size = System::Drawing::Size(150, 35);
			   this->btnDeleteSupplier->TabIndex = 16;
			   this->btnDeleteSupplier->Text = L"Delete";
			   this->btnDeleteSupplier->UseVisualStyleBackColor = false;
			   this->btnDeleteSupplier->Click += gcnew System::EventHandler(this, &Dashboard::btnDeleteSupplier_Click);
			   // 
			   // dgvSuppliers
			   // 
			   this->dgvSuppliers->BackgroundColor = System::Drawing::Color::WhiteSmoke;
			   this->dgvSuppliers->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dgvSuppliers->Dock = System::Windows::Forms::DockStyle::Bottom;
			   this->dgvSuppliers->GridColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->dgvSuppliers->Location = System::Drawing::Point(0, 255);
			   this->dgvSuppliers->Name = L"dgvSuppliers";
			   this->dgvSuppliers->ReadOnly = true;
			   this->dgvSuppliers->RowHeadersWidth = 62;
			   this->dgvSuppliers->RowTemplate->Height = 28;
			   this->dgvSuppliers->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dgvSuppliers->Size = System::Drawing::Size(982, 515);
			   this->dgvSuppliers->TabIndex = 17;
			   // 
			   // panelInventory
			   // 
			   this->panelInventory->BackColor = System::Drawing::Color::WhiteSmoke;
			   this->panelInventory->Controls->Add(this->lblInventoryTitle);
			   this->panelInventory->Controls->Add(this->btnRefreshInventory);
			   this->panelInventory->Controls->Add(this->dgvInventory);
			   this->panelInventory->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->panelInventory->Location = System::Drawing::Point(200, 98);
			   this->panelInventory->Name = L"panelInventory";
			   this->panelInventory->Size = System::Drawing::Size(982, 770);
			   this->panelInventory->TabIndex = 18;
			   this->panelInventory->Visible = false;
			   // 
			   // lblInventoryTitle
			   // 
			   this->lblInventoryTitle->AutoSize = true;
			   this->lblInventoryTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold));
			   this->lblInventoryTitle->ForeColor = System::Drawing::Color::FromArgb(30, 74, 122);
			   this->lblInventoryTitle->Location = System::Drawing::Point(21, 20);
			   this->lblInventoryTitle->Name = L"lblInventoryTitle";
			   this->lblInventoryTitle->Size = System::Drawing::Size(633, 48);
			   this->lblInventoryTitle->TabIndex = 0;
			   this->lblInventoryTitle->Text = L"Inventory — Red = Low Stock (< 10)";
			   // 
			   // btnRefreshInventory
			   // 
			   this->btnRefreshInventory->BackColor = System::Drawing::Color::FromArgb(41, 98, 158);
			   this->btnRefreshInventory->FlatAppearance->BorderSize = 0;
			   this->btnRefreshInventory->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnRefreshInventory->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			   this->btnRefreshInventory->ForeColor = System::Drawing::Color::White;
			   this->btnRefreshInventory->Location = System::Drawing::Point(800, 15);
			   this->btnRefreshInventory->Name = L"btnRefreshInventory";
			   this->btnRefreshInventory->Size = System::Drawing::Size(150, 45);
			   this->btnRefreshInventory->TabIndex = 1;
			   this->btnRefreshInventory->Text = L"Refresh";
			   this->btnRefreshInventory->UseVisualStyleBackColor = false;
			   this->btnRefreshInventory->Click += gcnew System::EventHandler(this, &Dashboard::btnRefreshInventory_Click);
			   // 
			   // dgvInventory
			   // 
			   this->dgvInventory->BackgroundColor = System::Drawing::Color::WhiteSmoke;
			   this->dgvInventory->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dgvInventory->Dock = System::Windows::Forms::DockStyle::Bottom;
			   this->dgvInventory->GridColor = System::Drawing::Color::FromArgb(186, 214, 240);
			   this->dgvInventory->Location = System::Drawing::Point(0, 80);
			   this->dgvInventory->Name = L"dgvInventory";
			   this->dgvInventory->ReadOnly = true;
			   this->dgvInventory->RowHeadersWidth = 62;
			   this->dgvInventory->RowTemplate->Height = 28;
			   this->dgvInventory->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dgvInventory->Size = System::Drawing::Size(982, 690);
			   this->dgvInventory->TabIndex = 2;
			   this->dgvInventory->CellFormatting += gcnew System::Windows::Forms::DataGridViewCellFormattingEventHandler(this, &Dashboard::dgvInventory_CellFormatting);
			   // 
			   // Dashboard
			   // 
			   this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->BackColor = System::Drawing::Color::WhiteSmoke;
			   this->ClientSize = System::Drawing::Size(1182, 868);
			   this->Controls->Add(this->panelInventory);
			   this->Controls->Add(this->panelSuppliers);
			   this->Controls->Add(this->panelSalesReport);
			   this->Controls->Add(this->panelSales);
			   this->Controls->Add(this->panelManageMedicines);
			   this->Controls->Add(this->pnlAddMedicine);
			   this->Controls->Add(this->pnlHome);
			   this->Controls->Add(this->panel2);
			   this->Controls->Add(this->panel1);
			   this->Name = L"Dashboard";
			   this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			   this->Text = L"Smart Pharmacy - Dashboard";
			   this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			   this->panel1->ResumeLayout(false);
			   this->panel2->ResumeLayout(false);
			   this->panel2->PerformLayout();
			   this->pnlHome->ResumeLayout(false);
			   this->pnlToday->ResumeLayout(false);
			   this->pnlToday->PerformLayout();
			   this->pnlInvoices->ResumeLayout(false);
			   this->pnlInvoices->PerformLayout();
			   this->pnlProducts->ResumeLayout(false);
			   this->pnlProducts->PerformLayout();
			   this->pnlLowStock->ResumeLayout(false);
			   this->pnlLowStock->PerformLayout();
			   this->pnlExpiring->ResumeLayout(false);
			   this->pnlExpiring->PerformLayout();
			   this->pnlWeekSales->ResumeLayout(false);
			   this->pnlWeekSales->PerformLayout();
			   this->pnlMonthSales->ResumeLayout(false);
			   this->pnlMonthSales->PerformLayout();
			   this->pnlProfit->ResumeLayout(false);
			   this->pnlProfit->PerformLayout();
			   this->pnlTopSelling->ResumeLayout(false);
			   this->pnlTopSelling->PerformLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvTopSelling))->EndInit();
			   this->pnlPayments->ResumeLayout(false);
			   this->pnlPayments->PerformLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPayments))->EndInit();
			   this->pnlAddMedicine->ResumeLayout(false);
			   this->pnlAddMedicine->PerformLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvRecentMedicines))->EndInit();
			   this->panelManageMedicines->ResumeLayout(false);
			   this->panelManageMedicines->PerformLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			   this->panelSales->ResumeLayout(false);
			   this->panelSales->PerformLayout();
			   this->panelSalesReport->ResumeLayout(false);
			   this->panelSalesReport->PerformLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSalesReport))->EndInit();
			   this->panelSuppliers->ResumeLayout(false);
			   this->panelSuppliers->PerformLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSuppliers))->EndInit();
			   this->panelInventory->ResumeLayout(false);
			   this->panelInventory->PerformLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvInventory))->EndInit();
			   this->ResumeLayout(false);

		   }
#pragma endregion

	private: void LoadDashboardStats() {
		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			conn->Open();

			MySqlCommand^ cmdToday = gcnew MySqlCommand(
				"SELECT COALESCE(SUM(total_price),0) FROM sales WHERE DATE(sale_date) = CURDATE()", conn);
			lblTodayValue->Text = L"\u20B9" + String::Format("{0:F2}", cmdToday->ExecuteScalar());

			MySqlCommand^ cmdInv = gcnew MySqlCommand(
				"SELECT COUNT(*) FROM sales WHERE DATE(sale_date) = CURDATE()", conn);
			lblInvoicesValue->Text = cmdInv->ExecuteScalar()->ToString();

			MySqlCommand^ cmdProd = gcnew MySqlCommand("SELECT COUNT(*) FROM medicines", conn);
			lblProductsValue->Text = cmdProd->ExecuteScalar()->ToString();

			MySqlCommand^ cmdLow = gcnew MySqlCommand(
				"SELECT COUNT(*) FROM medicines WHERE quantity < COALESCE(min_stock, 10)", conn);
			lblLowStockValue->Text = cmdLow->ExecuteScalar()->ToString();

			try {
				MySqlCommand^ cmdExp = gcnew MySqlCommand(
					"SELECT COUNT(*) FROM batches WHERE expiry_date BETWEEN CURDATE() AND DATE_ADD(CURDATE(), INTERVAL 30 DAY) AND quantity > 0", conn);
				lblExpiringValue->Text = cmdExp->ExecuteScalar()->ToString();
			}
			catch (Exception^) { lblExpiringValue->Text = "0"; }

			MySqlCommand^ cmdWeek = gcnew MySqlCommand(
				"SELECT COALESCE(SUM(total_price),0) FROM sales WHERE YEARWEEK(sale_date,1) = YEARWEEK(CURDATE(),1)", conn);
			lblWeekValue->Text = L"\u20B9" + String::Format("{0:F2}", cmdWeek->ExecuteScalar());

			MySqlCommand^ cmdMonth = gcnew MySqlCommand(
				"SELECT COALESCE(SUM(total_price),0) FROM sales WHERE YEAR(sale_date)=YEAR(CURDATE()) AND MONTH(sale_date)=MONTH(CURDATE())", conn);
			lblMonthValue->Text = L"\u20B9" + String::Format("{0:F2}", cmdMonth->ExecuteScalar());

			MySqlCommand^ cmdProfit = gcnew MySqlCommand(
				"SELECT COALESCE(SUM((s.price_per_unit - COALESCE(m.purchase_price,0)) * s.quantity_sold),0) "
				"FROM sales s LEFT JOIN medicines m ON s.medicine_id = m.id "
				"WHERE DATE(s.sale_date) = CURDATE()", conn);
			lblProfitValue->Text = L"\u20B9" + String::Format("{0:F2}", cmdProfit->ExecuteScalar());

			conn->Close();
		}
		catch (Exception^) {}

		LoadTopSelling();
		LoadPaymentsToday();
	}

	private: void LoadTopSelling() {
		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter(
				gcnew MySqlCommand(
					"SELECT medicine_name AS Medicine, SUM(quantity_sold) AS Sold "
					"FROM sales GROUP BY medicine_name ORDER BY Sold DESC LIMIT 5", conn));
			System::Data::DataTable^ dt = gcnew System::Data::DataTable();
			da->Fill(dt);
			dgvTopSelling->DataSource = dt;
		}
		catch (Exception^) {}
	}

	private: void LoadPaymentsToday() {
		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter(
				gcnew MySqlCommand(
					"SELECT COALESCE(payment_method,'Cash') AS Method, COUNT(*) AS Sales, COALESCE(SUM(total_price),0) AS Total "
					"FROM sales WHERE DATE(sale_date)=CURDATE() GROUP BY COALESCE(payment_method,'Cash')", conn));
			System::Data::DataTable^ dt = gcnew System::Data::DataTable();
			da->Fill(dt);
			dgvPayments->DataSource = dt;
		}
		catch (Exception^) {}
	}

		   // ===== Supplier field validation helpers =====
	private: bool IsValidPhone(String^ phone) {
		if (phone == nullptr) return false;
		if (phone->Length != 10) return false;
		for (int i = 0; i < phone->Length; i++) {
			if (!Char::IsDigit(phone[i])) return false;
		}
		bool allSame = true;
		for (int i = 1; i < phone->Length; i++) {
			if (phone[i] != phone[0]) { allSame = false; break; }
		}
		if (allSame) return false;
		return true;
	}

	private: bool IsValidAddress(String^ address) {
		if (address == nullptr) return false;
		String^ trimmed = address->Trim();
		if (trimmed->Length < 5) return false;
		bool hasLetter = false;
		for (int i = 0; i < trimmed->Length; i++) {
			if (Char::IsLetter(trimmed[i])) { hasLetter = true; break; }
		}
		if (!hasLetter) return false;
		bool allSame = true;
		for (int i = 1; i < trimmed->Length; i++) {
			if (trimmed[i] != trimmed[0]) { allSame = false; break; }
		}
		if (allSame) return false;
		return true;
	}

	private: void LoadMedSupplierCombo() {
		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter(gcnew MySqlCommand("SELECT id, name FROM suppliers ORDER BY name", conn));
			System::Data::DataTable^ dt = gcnew System::Data::DataTable();
			da->Fill(dt);
			cmbMedSupplier->DataSource = dt;
			cmbMedSupplier->DisplayMember = "name";
			cmbMedSupplier->ValueMember = "id";
			cmbMedSupplier->SelectedIndex = -1;
		}
		catch (Exception^) {}
	}

	private: void LoadRecentMedicines() {
		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter(
				gcnew MySqlCommand("SELECT id, name, price, quantity FROM medicines ORDER BY id DESC LIMIT 5", conn));
			System::Data::DataTable^ dt = gcnew System::Data::DataTable();
			da->Fill(dt);
			dgvRecentMedicines->DataSource = dt;
			if (dgvRecentMedicines->Columns->Count > 0) {
				dgvRecentMedicines->Columns["id"]->HeaderText = "ID";
				dgvRecentMedicines->Columns["name"]->HeaderText = "Medicine";
				dgvRecentMedicines->Columns["price"]->HeaderText = "Price";
				dgvRecentMedicines->Columns["quantity"]->HeaderText = "Qty";
			}
		}
		catch (Exception^) {}
	}

	private: void ApplyRolePermissions()
	{
		button1->Visible = false;
		button8->Visible = false;
		button2->Visible = false;
		btnSalesReport->Visible = false;
		btnSuppliers->Visible = false;
		button3->Visible = false;
		btnBackup->Visible = false;
		btnManageUsers->Visible = false;
		btnPurchases->Visible = false;

		btnHome->Visible = true;
		btnTheme->Visible = true;
		button4->Visible = true;

		if (userRole == "Admin")
		{
			button1->Visible = true;
			button8->Visible = true;
			button2->Visible = true;
			btnSalesReport->Visible = true;
			btnSuppliers->Visible = true;
			button3->Visible = true;
			btnBackup->Visible = true;
			btnManageUsers->Visible = true;
			btnPurchases->Visible = true;
		}
		else if (userRole == "Pharmacist")
		{
			button1->Visible = true;
			button8->Visible = true;
			button2->Visible = true;
			btnSalesReport->Visible = true;
			btnSuppliers->Visible = true;
			button3->Visible = true;
			btnPurchases->Visible = true;
		}
		else if (userRole == "Cashier")
		{
			button2->Visible = true;
		}
	}
	private: void HideAllPanels() {
		pnlHome->Visible = false;
		pnlAddMedicine->Visible = false;
		panelManageMedicines->Visible = false;
		panelSales->Visible = false;
		panelSalesReport->Visible = false;
		panelSuppliers->Visible = false;
		panelInventory->Visible = false;
	}

	private: void ApplyTheme(bool dark) {
		System::Drawing::Color bg = dark ? System::Drawing::Color::FromArgb(30, 30, 30) : System::Drawing::Color::WhiteSmoke;
		System::Drawing::Color sidebarBg = dark ? System::Drawing::Color::FromArgb(15, 22, 35) : System::Drawing::Color::FromArgb(25, 42, 71);
		System::Drawing::Color headerBg = dark ? System::Drawing::Color::FromArgb(20, 35, 55) : System::Drawing::Color::FromArgb(30, 74, 122);
		System::Drawing::Color textColor = dark ? System::Drawing::Color::White : System::Drawing::Color::FromArgb(30, 74, 122);
		this->BackColor = bg;
		panel1->BackColor = sidebarBg;
		panel2->BackColor = headerBg;
		pnlHome->BackColor = bg;
		pnlTopSelling->BackColor = bg;
		pnlPayments->BackColor = bg;
		lblTopSellingTitle->ForeColor = textColor;
		lblPaymentsTitle->ForeColor = textColor;
		dgvTopSelling->BackgroundColor = bg;
		dgvPayments->BackgroundColor = bg;
		pnlAddMedicine->BackColor = bg;
		panelManageMedicines->BackColor = bg;
		panelSales->BackColor = bg;
		panelSalesReport->BackColor = bg;
		panelSuppliers->BackColor = bg;
		panelInventory->BackColor = bg;
		label13->BackColor = bg;
		label13->ForeColor = textColor;
		dataGridView1->BackgroundColor = bg;
		dgvSalesReport->BackgroundColor = bg;
		dgvSuppliers->BackgroundColor = bg;
		dgvInventory->BackgroundColor = bg;
		btnTheme->Text = dark ? L"Light Mode" : L"Dark Mode";
		btnTheme->BackColor = dark ? System::Drawing::Color::FromArgb(50, 50, 50) : System::Drawing::Color::FromArgb(30, 74, 122);
	}

	private: void LoadSalesReport() {
		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			conn->Open();
			MySqlCommand^ cmd = gcnew MySqlCommand("SELECT * FROM sales ORDER BY sale_date DESC", conn);
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter(cmd);
			System::Data::DataTable^ dt = gcnew System::Data::DataTable();
			da->Fill(dt);
			dgvSalesReport->DataSource = dt;
			MySqlCommand^ sumCmd = gcnew MySqlCommand(
				"SELECT COUNT(*) as transactions, COALESCE(SUM(quantity_sold),0) as total_units, COALESCE(SUM(total_price),0) as total_revenue FROM sales", conn);
			MySqlDataReader^ reader = sumCmd->ExecuteReader();
			if (reader->Read()) {
				lblTotalSales->Text = "Total Sales: " + reader["total_units"]->ToString() + " units";
				lblTotalRevenue->Text = L"Total Revenue: \u20B9" + String::Format("{0:F2}", reader["total_revenue"]);
				lblTotalProfit->Text = "Total Transactions: " + reader["transactions"]->ToString();
			}
			reader->Close();
			conn->Close();
		}
		catch (Exception^ ex) { MessageBox::Show("Error: " + ex->Message); }
	}

	private: void LoadSuppliers() {
		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter(gcnew MySqlCommand("SELECT * FROM suppliers", conn));
			System::Data::DataTable^ dt = gcnew System::Data::DataTable();
			da->Fill(dt);
			dgvSuppliers->DataSource = dt;
		}
		catch (Exception^ ex) { MessageBox::Show("Error: " + ex->Message); }
	}

	private: void LoadInventory() {
		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter(
				gcnew MySqlCommand("SELECT id, name, price, quantity, expiry_day, expiry_month, active_ingredient FROM medicines ORDER BY quantity ASC", conn));
			System::Data::DataTable^ dt = gcnew System::Data::DataTable();
			da->Fill(dt);
			dgvInventory->DataSource = dt;
		}
		catch (Exception^ ex) { MessageBox::Show("Error: " + ex->Message); }
	}
	private: bool IsAdmin()
	{
		return userRole == "Admin";
	}

	private: bool IsPharmacist()
	{
		return userRole == "Pharmacist";
	}

	private: bool CanManageMedicines()
	{
		return IsAdmin() || IsPharmacist();
	}

	private: bool CanAccessSales()
	{
		return IsAdmin() || IsPharmacist() || userRole == "Cashier";
	}
	private: System::Void btnHome_Click(System::Object^ sender, System::EventArgs^ e) {
		HideAllPanels();
		pnlHome->Visible = true;
		pnlHome->BringToFront();
		LoadDashboardStats();
	}
	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {

		if (!CanManageMedicines())
		{
			MessageBox::Show(
				"You do not have permission to access Add Medicine.",
				"Access Denied",
				MessageBoxButtons::OK,
				MessageBoxIcon::Warning
			);
			return;
		}

		HideAllPanels();
		pnlAddMedicine->Visible = true;
		pnlAddMedicine->BringToFront();
		LoadMedSupplierCombo();
		LoadRecentMedicines();
	}
	private: System::Void button8_Click(System::Object^ sender, System::EventArgs^ e) {

		if (!CanManageMedicines())
		{
			MessageBox::Show(
				"You do not have permission to manage medicines.",
				"Access Denied",
				MessageBoxButtons::OK,
				MessageBoxIcon::Warning
			);
			return;
		}

		HideAllPanels();
		panelManageMedicines->Visible = true;
		panelManageMedicines->BringToFront();

		try {
			String^ connString =
				"datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";

			MySqlConnection^ conn = gcnew MySqlConnection(connString);

			MySqlDataAdapter^ da =
				gcnew MySqlDataAdapter(
					gcnew MySqlCommand("SELECT * FROM medicines", conn)
				);

			System::Data::DataTable^ dt =
				gcnew System::Data::DataTable();

			da->Fill(dt);
			dataGridView1->DataSource = dt;
		}
		catch (Exception^ ex) {
			MessageBox::Show("Error: " + ex->Message);
		}
	}
	private: System::Void button2_Click(System::Object^ sender, System::EventArgs^ e) {

		if (!CanAccessSales())
		{
			MessageBox::Show(
				"You do not have permission to access Sales and Billing.",
				"Access Denied",
				MessageBoxButtons::OK,
				MessageBoxIcon::Warning
			);
			return;
		}

		HideAllPanels();
		panelSales->Visible = true;
		panelSales->BringToFront();
	}
	private: System::Void btnSalesReport_Click(System::Object^ sender, System::EventArgs^ e) {

		if (!IsAdmin() && !IsPharmacist())
		{
			MessageBox::Show(
				"You do not have permission to access Sales Report.",
				"Access Denied",
				MessageBoxButtons::OK,
				MessageBoxIcon::Warning
			);
			return;
		}

		HideAllPanels();
		panelSalesReport->Visible = true;
		panelSalesReport->BringToFront();
		LoadSalesReport();
	}
	private: System::Void btnSuppliers_Click(System::Object^ sender, System::EventArgs^ e) {

		if (!IsAdmin() && !IsPharmacist())
		{
			MessageBox::Show(
				"You do not have permission to access Suppliers.",
				"Access Denied",
				MessageBoxButtons::OK,
				MessageBoxIcon::Warning
			);
			return;
		}

		HideAllPanels();
		panelSuppliers->Visible = true;
		panelSuppliers->BringToFront();
		LoadSuppliers();
	}
	private: System::Void button3_Click(System::Object^ sender, System::EventArgs^ e) {

		if (!IsAdmin() && !IsPharmacist())
		{
			MessageBox::Show(
				"You do not have permission to access Inventory.",
				"Access Denied",
				MessageBoxButtons::OK,
				MessageBoxIcon::Warning
			);
			return;
		}

		HideAllPanels();
		panelInventory->Visible = true;
		panelInventory->BringToFront();
		LoadInventory();
	}
	private: System::Void btnPurchases_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!IsAdmin() && !IsPharmacist())
		{
			MessageBox::Show(
				"You do not have permission to access Purchase Orders.",
				"Access Denied",
				MessageBoxButtons::OK,
				MessageBoxIcon::Warning
			);
			return;
		}

		PurchaseOrder^ po = gcnew PurchaseOrder();
		po->ShowDialog();
		LoadDashboardStats();
	}
	private: System::Void button4_Click(System::Object^ sender, System::EventArgs^ e) {
		System::Windows::Forms::Application::Restart();
	}
	private: System::Void btnRefreshReport_Click(System::Object^ sender, System::EventArgs^ e) { LoadSalesReport(); }
	private: System::Void btnRefreshInventory_Click(System::Object^ sender, System::EventArgs^ e) { LoadInventory(); }
	private: System::Void btnTheme_Click(System::Object^ sender, System::EventArgs^ e) {
		isDarkMode = !isDarkMode; ApplyTheme(isDarkMode);
	}

	private: System::Void btnBackup_Click(System::Object^ sender, System::EventArgs^ e) {

		if (!IsAdmin())
		{
			MessageBox::Show(
				"Only Admin can perform database backups.",
				"Access Denied",
				MessageBoxButtons::OK,
				MessageBoxIcon::Warning
			);
			return;
		}

		try {
			String^ mysqldumpPath =
				"C:\\Program Files\\MySQL\\MySQL Server 8.0\\bin\\mysqldump.exe";

			String^ date =
				DateTime::Now.ToString("yyyy-MM-dd_HH-mm");

			String^ backupFolder =
				System::Environment::GetFolderPath(System::Environment::SpecialFolder::MyDocuments)
				+ "\\PharmacyBackups";

			if (!System::IO::Directory::Exists(backupFolder))
			{
				System::IO::Directory::CreateDirectory(backupFolder);
			}

			String^ backupFile =
				backupFolder + "\\pharmacy_backup_" + date + ".sql";

			System::Diagnostics::ProcessStartInfo^ psi =
				gcnew System::Diagnostics::ProcessStartInfo();

			psi->FileName = mysqldumpPath;
			psi->Arguments = "-u root --password= pharmacy_db";
			psi->RedirectStandardOutput = true;
			psi->UseShellExecute = false;
			psi->CreateNoWindow = true;

			System::Diagnostics::Process^ process =
				gcnew System::Diagnostics::Process();

			process->StartInfo = psi;
			process->Start();

			String^ output =
				process->StandardOutput->ReadToEnd();

			process->WaitForExit();

			System::IO::File::WriteAllText(backupFile, output);

			MessageBox::Show(
				"Backup saved!\n" + backupFile,
				"Backup Complete",
				MessageBoxButtons::OK,
				MessageBoxIcon::Information
			);
		}
		catch (Exception^ ex) {
			MessageBox::Show(
				"Backup failed: " + ex->Message,
				"Error",
				MessageBoxButtons::OK,
				MessageBoxIcon::Error
			);
		}
	}

	private: System::Void dgvInventory_CellFormatting(System::Object^ sender, System::Windows::Forms::DataGridViewCellFormattingEventArgs^ e) {
		if (dgvInventory->Columns[e->ColumnIndex]->Name == "quantity") {
			int qty;
			if (e->Value != nullptr && int::TryParse(e->Value->ToString(), qty)) {
				if (qty < 10) {
					dgvInventory->Rows[e->RowIndex]->DefaultCellStyle->BackColor = System::Drawing::Color::FromArgb(255, 200, 200);
					dgvInventory->Rows[e->RowIndex]->DefaultCellStyle->ForeColor = System::Drawing::Color::DarkRed;
				}
				else {
					dgvInventory->Rows[e->RowIndex]->DefaultCellStyle->BackColor = System::Drawing::Color::White;
					dgvInventory->Rows[e->RowIndex]->DefaultCellStyle->ForeColor = System::Drawing::Color::Black;
				}
			}
		}
	}

	private: System::Void panel2_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {}

	private: System::Void button5_Click(System::Object^ sender, System::EventArgs^ e) {
		if (txtMedicineID->Text->Trim() == "" || txtMedName->Text->Trim() == "" || txtSellingPrice->Text->Trim() == "") {
			MessageBox::Show("Please fill Medicine ID, Name and Selling Price (required fields)!", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		int medID;
		if (!int::TryParse(txtMedicineID->Text, medID)) {
			MessageBox::Show("Medicine ID must be a number!", "Invalid ID", MessageBoxButtons::OK, MessageBoxIcon::Error);
			return;
		}
		double sellingPrice;
		if (!double::TryParse(txtSellingPrice->Text, sellingPrice)) {
			MessageBox::Show("Selling Price must be a number!", "Invalid Price", MessageBoxButtons::OK, MessageBoxIcon::Error);
			return;
		}
		double mrp; if (!double::TryParse(txtMRP->Text, mrp)) mrp = 0;
		double gst; if (!double::TryParse(txtGST->Text, gst)) gst = 0;
		int minStock; if (!int::TryParse(txtMinStock->Text, minStock)) minStock = 10;

		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"INSERT INTO medicines (id, name, generic_name, brand, category, manufacturer, active_ingredient, "
				"price, mrp, gst_percent, min_stock, supplier_id, rack_location, barcode, hsn_code, quantity) "
				"VALUES (@id,@name,@generic,@brand,@cat,@manu,@active,@price,@mrp,@gst,@minstock,@supplier,@rack,@barcode,@hsn,0)", conn);
			cmd->Parameters->AddWithValue("@id", medID);
			cmd->Parameters->AddWithValue("@name", txtMedName->Text->Trim());
			cmd->Parameters->AddWithValue("@generic", txtGenericName->Text->Trim());
			cmd->Parameters->AddWithValue("@brand", txtBrand->Text->Trim());
			cmd->Parameters->AddWithValue("@cat", txtCategory->Text->Trim());
			cmd->Parameters->AddWithValue("@manu", txtManufacturer->Text->Trim());
			cmd->Parameters->AddWithValue("@active", txtActiveIngredient->Text->Trim());
			cmd->Parameters->AddWithValue("@price", sellingPrice);
			cmd->Parameters->AddWithValue("@mrp", mrp);
			cmd->Parameters->AddWithValue("@gst", gst);
			cmd->Parameters->AddWithValue("@minstock", minStock);
			if (cmbMedSupplier->SelectedValue != nullptr)
				cmd->Parameters->AddWithValue("@supplier", Convert::ToInt32(cmbMedSupplier->SelectedValue));
			else
				cmd->Parameters->AddWithValue("@supplier", DBNull::Value);
			cmd->Parameters->AddWithValue("@rack", txtRackLocation->Text->Trim());
			cmd->Parameters->AddWithValue("@barcode", txtBarcode->Text->Trim());
			cmd->Parameters->AddWithValue("@hsn", txtHSN->Text->Trim());

			conn->Open();
			cmd->ExecuteNonQuery();
			conn->Close();

			LoadDashboardStats();
			LoadRecentMedicines();

			MessageBox::Show("Medicine added to catalog!\nUse Purchase Orders to add stock (batches).", "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);

			txtMedicineID->Text = ""; txtMedName->Text = ""; txtGenericName->Text = ""; txtBrand->Text = "";
			txtCategory->Text = ""; txtManufacturer->Text = ""; txtActiveIngredient->Text = "";
			txtSellingPrice->Text = ""; txtMRP->Text = ""; txtGST->Text = ""; txtMinStock->Text = "";
			txtRackLocation->Text = ""; txtBarcode->Text = ""; txtHSN->Text = "";
			if (cmbMedSupplier->Items->Count > 0) cmbMedSupplier->SelectedIndex = -1;
		}
		catch (Exception^ ex) { MessageBox::Show("Error: " + ex->Message); }
	}

	private: System::Void button6_Click(System::Object^ sender, System::EventArgs^ e) {
		if (dataGridView1->SelectedRows->Count > 0) {
			String^ selectedId = dataGridView1->CurrentRow->Cells["id"]->Value->ToString();
			System::Windows::Forms::DialogResult result = MessageBox::Show("Are you sure you want to delete this medicine?",
				"Confirm Delete", MessageBoxButtons::YesNo, MessageBoxIcon::Warning);
			if (result == System::Windows::Forms::DialogResult::Yes) {
				try {
					String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
					MySqlConnection^ conn = gcnew MySqlConnection(connString);
					conn->Open();
					MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM medicines WHERE id = " + selectedId, conn);
					cmd->ExecuteNonQuery();
					MySqlDataAdapter^ da = gcnew MySqlDataAdapter(gcnew MySqlCommand("SELECT * FROM medicines", conn));
					System::Data::DataTable^ dt = gcnew System::Data::DataTable();
					da->Fill(dt);
					dataGridView1->DataSource = dt;
					conn->Close();

					LoadDashboardStats();
					LoadRecentMedicines();

					MessageBox::Show("Deleted successfully!", "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
				}
				catch (Exception^ ex) { MessageBox::Show("Error: " + ex->Message); }
			}
		}
		else { MessageBox::Show("Please select a row first.", "Select Row", MessageBoxButtons::OK, MessageBoxIcon::Information); }
	}

	private: System::Void button7_Click(System::Object^ sender, System::EventArgs^ e) {
		if (dataGridView1->SelectedRows->Count > 0) {
			try {
				String^ selectedId = dataGridView1->CurrentRow->Cells["id"]->Value->ToString();
				String^ newName = dataGridView1->CurrentRow->Cells["name"]->Value->ToString();
				String^ newPrice = dataGridView1->CurrentRow->Cells["price"]->Value->ToString();
				String^ newQty = dataGridView1->CurrentRow->Cells["quantity"]->Value->ToString();
				System::Windows::Forms::DialogResult result = MessageBox::Show("Update this medicine's name/price/quantity?",
					"Confirm Update", MessageBoxButtons::YesNo, MessageBoxIcon::Question);
				if (result == System::Windows::Forms::DialogResult::Yes) {
					String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
					MySqlConnection^ conn = gcnew MySqlConnection(connString);
					String^ query = "UPDATE medicines SET name='" + newName + "', price='" + newPrice
						+ "', quantity='" + newQty + "' WHERE id=" + selectedId;
					MySqlCommand^ cmd = gcnew MySqlCommand(query, conn);
					conn->Open();
					cmd->ExecuteNonQuery();
					conn->Close();

					LoadDashboardStats();
					LoadRecentMedicines();

					MessageBox::Show("Updated successfully! (For full catalog details, delete and re-add via Add Medicine.)", "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
				}
			}
			catch (Exception^ ex) { MessageBox::Show("Error: " + ex->Message); }
		}
		else { MessageBox::Show("Please select a row first.", "Select Row", MessageBoxButtons::OK, MessageBoxIcon::Warning); }
	}

	private: System::Void textBox6_TextChanged(System::Object^ sender, System::EventArgs^ e) {
		if (txtSearch->Text != "Search by Name or ID") {
			try {
				String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
				MySqlConnection^ conn = gcnew MySqlConnection(connString);
				String^ query = "SELECT * FROM medicines WHERE name LIKE '%" + txtSearch->Text + "%' OR id LIKE '%" + txtSearch->Text + "%'";
				MySqlDataAdapter^ adapter = gcnew MySqlDataAdapter(gcnew MySqlCommand(query, conn));
				System::Data::DataTable^ table = gcnew System::Data::DataTable();
				adapter->Fill(table);
				dataGridView1->DataSource = table;
			}
			catch (Exception^) {}
		}
	}
	private: System::Void txtSearch_Enter(System::Object^ sender, System::EventArgs^ e) {
		if (txtSearch->Text == "Search by Name or ID") { txtSearch->Text = ""; txtSearch->ForeColor = System::Drawing::Color::Black; }
	}
	private: System::Void txtSearch_Leave(System::Object^ sender, System::EventArgs^ e) {
		if (txtSearch->Text == "") { txtSearch->Text = "Search by Name or ID"; txtSearch->ForeColor = System::Drawing::Color::Gray; }
	}
	private: System::Void dataGridView1_CellContentClick_1(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {}

	private: System::Void txtSaleMedID_Enter(System::Object^ sender, System::EventArgs^ e) {
		if (txtSaleMedID->Text == "Medicine ID") { txtSaleMedID->Text = ""; txtSaleMedID->ForeColor = System::Drawing::Color::Black; }
	}
	private: System::Void txtSaleMedID_Leave(System::Object^ sender, System::EventArgs^ e) {
		if (txtSaleMedID->Text == "") { txtSaleMedID->Text = "Medicine ID"; txtSaleMedID->ForeColor = System::Drawing::Color::Gray; }
	}
	private: System::Void txtSaleQty_Enter(System::Object^ sender, System::EventArgs^ e) {
		if (txtSaleQty->Text == "Quantity") { txtSaleQty->Text = ""; txtSaleQty->ForeColor = System::Drawing::Color::Black; }
	}
	private: System::Void txtSaleQty_Leave(System::Object^ sender, System::EventArgs^ e) {
		if (txtSaleQty->Text == "") { txtSaleQty->Text = "Quantity"; txtSaleQty->ForeColor = System::Drawing::Color::Gray; }
	}
	private: System::Void txtStaffName_Enter(System::Object^ sender, System::EventArgs^ e) {
		if (txtStaffName->Text == "Staff Name") { txtStaffName->Text = ""; txtStaffName->ForeColor = System::Drawing::Color::Black; }
	}
	private: System::Void txtStaffName_Leave(System::Object^ sender, System::EventArgs^ e) {
		if (txtStaffName->Text == "") { txtStaffName->Text = "Staff Name"; txtStaffName->ForeColor = System::Drawing::Color::Gray; }
	}

	private: System::Void btnSell_Click(System::Object^ sender, System::EventArgs^ e) {
		if (txtSaleMedID->Text == "Medicine ID" || txtSaleQty->Text == "Quantity" ||
			txtSaleMedID->Text->Trim() == "" || txtSaleQty->Text->Trim() == "") {
			MessageBox::Show("Please enter Medicine ID and Quantity.", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		String^ staffName = (txtStaffName->Text == "Staff Name" || txtStaffName->Text->Trim() == "") ? "Unknown" : txtStaffName->Text;
		String^ paymentMethod = (cmbPaymentMethod->SelectedItem != nullptr) ? cmbPaymentMethod->SelectedItem->ToString() : "Cash";
		int medID, qtySold;
		if (!int::TryParse(txtSaleMedID->Text, medID) || !int::TryParse(txtSaleQty->Text, qtySold)) {
			MessageBox::Show("Please enter valid numbers only.", "Invalid Input", MessageBoxButtons::OK, MessageBoxIcon::Error);
			return;
		}
		if (qtySold <= 0) {
			MessageBox::Show("Quantity must be greater than zero.", "Invalid Quantity", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			conn->Open();
			MySqlCommand^ selectCmd = gcnew MySqlCommand("SELECT name, quantity, price FROM medicines WHERE id = @id", conn);
			selectCmd->Parameters->AddWithValue("@id", medID);
			MySqlDataReader^ reader = selectCmd->ExecuteReader();
			if (!reader->Read()) {
				reader->Close();
				MySqlCommand^ altCmd = gcnew MySqlCommand(
					"SELECT m2.name, m2.quantity FROM medicines m1 "
					"JOIN medicines m2 ON m1.active_ingredient = m2.active_ingredient "
					"WHERE m1.id = @id AND m2.id != @id AND m2.quantity > 0 AND m1.active_ingredient != ''", conn);
				altCmd->Parameters->AddWithValue("@id", medID);
				MySqlDataReader^ altReader = altCmd->ExecuteReader();
				String^ altMsg = "Medicine not found!\n\nAlternatives with same active ingredient:\n\n";
				bool found = false;
				while (altReader->Read()) { found = true; altMsg += "- " + altReader["name"]->ToString() + " (Stock: " + altReader["quantity"]->ToString() + ")\n"; }
				altReader->Close(); conn->Close();
				MessageBox::Show(found ? altMsg : "Medicine not found and no alternatives available.",
					found ? "Alternatives Found" : "Not Found", MessageBoxButtons::OK,
					found ? MessageBoxIcon::Information : MessageBoxIcon::Error);
				return;
			}
			String^ medName = reader["name"]->ToString();
			int currentQty = int::Parse(reader["quantity"]->ToString());
			double price = double::Parse(reader["price"]->ToString());
			reader->Close();
			if (qtySold > currentQty) {
				MessageBox::Show("Not enough stock!\nAvailable: " + currentQty.ToString(), "Insufficient Stock", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				conn->Close(); return;
			}
			System::Windows::Forms::DialogResult confirm = MessageBox::Show(
				"Sell " + qtySold.ToString() + " units of [" + medName + "]?\nStaff: " + staffName + "\nPayment: " + paymentMethod
				+ "\nTotal: \u20B9" + String::Format("{0:F2}", price * qtySold),
				"Confirm Sale", MessageBoxButtons::YesNo, MessageBoxIcon::Question);
			if (confirm == System::Windows::Forms::DialogResult::Yes) {
				MySqlCommand^ updateCmd = gcnew MySqlCommand("UPDATE medicines SET quantity = quantity - @qty WHERE id = @id", conn);
				updateCmd->Parameters->AddWithValue("@qty", qtySold);
				updateCmd->Parameters->AddWithValue("@id", medID);
				updateCmd->ExecuteNonQuery();

				// FEFO: deduct stock from the earliest-expiring batches first
				int remaining = qtySold;
				MySqlCommand^ batchSelect = gcnew MySqlCommand(
					"SELECT batch_id, quantity FROM batches WHERE medicine_id=@id AND quantity>0 ORDER BY expiry_date ASC", conn);
				batchSelect->Parameters->AddWithValue("@id", medID);
				MySqlDataReader^ batchReader = batchSelect->ExecuteReader();
				List<array<int>^>^ toDeduct = gcnew List<array<int>^>();
				while (batchReader->Read() && remaining > 0) {
					int batchId = Convert::ToInt32(batchReader["batch_id"]);
					int batchQty = Convert::ToInt32(batchReader["quantity"]);
					int deduct = Math::Min(batchQty, remaining);
					array<int>^ pair = gcnew array<int>(2);
					pair[0] = batchId; pair[1] = deduct;
					toDeduct->Add(pair);
					remaining -= deduct;
				}
				batchReader->Close();
				for each(array<int> ^ pair in toDeduct) {
					MySqlCommand^ upd = gcnew MySqlCommand("UPDATE batches SET quantity = quantity - @d WHERE batch_id=@bid", conn);
					upd->Parameters->AddWithValue("@d", pair[1]);
					upd->Parameters->AddWithValue("@bid", pair[0]);
					upd->ExecuteNonQuery();
				}

				double total = price * qtySold;
				MySqlCommand^ insertSale = gcnew MySqlCommand(
					"INSERT INTO sales (medicine_id, medicine_name, quantity_sold, price_per_unit, total_price, staff_name, payment_method) "
					"VALUES (@mid, @mname, @qty, @price, @total, @staff, @pay)", conn);
				insertSale->Parameters->AddWithValue("@mid", medID);
				insertSale->Parameters->AddWithValue("@mname", medName);
				insertSale->Parameters->AddWithValue("@qty", qtySold);
				insertSale->Parameters->AddWithValue("@price", price);
				insertSale->Parameters->AddWithValue("@total", total);
				insertSale->Parameters->AddWithValue("@staff", staffName);
				insertSale->Parameters->AddWithValue("@pay", paymentMethod);
				insertSale->ExecuteNonQuery();
				conn->Close();

				LoadDashboardStats();

				lblSaleResult->ForeColor = System::Drawing::Color::FromArgb(41, 98, 158);
				lblSaleResult->Text = "Sale by " + staffName + " | " + qtySold.ToString() + " units of " + medName + " | " + paymentMethod + " | \u20B9" + String::Format("{0:F2}", total);
				txtSaleMedID->Text = "Medicine ID"; txtSaleMedID->ForeColor = System::Drawing::Color::Gray;
				txtSaleQty->Text = "Quantity"; txtSaleQty->ForeColor = System::Drawing::Color::Gray;
				txtStaffName->Text = "Staff Name"; txtStaffName->ForeColor = System::Drawing::Color::Gray;
				cmbPaymentMethod->SelectedIndex = 0;
				MessageBox::Show("Sale completed by " + staffName + "!\nTotal: \u20B9" + String::Format("{0:F2}", total),
					"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
			}
			else { conn->Close(); }
		}
		catch (Exception^ ex) { MessageBox::Show("Error: " + ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error); }
	}

	private: System::Void btnSaveSupplier_Click(System::Object^ sender, System::EventArgs^ e) {
		if (txtSupplierName->Text->Trim() == "") {
			MessageBox::Show("Please enter supplier name!", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		String^ phone = txtSupplierPhone->Text->Trim();
		String^ address = txtSupplierAddress->Text->Trim();

		if (!IsValidPhone(phone)) {
			MessageBox::Show(
				"Please enter a valid 10-digit phone number (digits only, and not all the same digit).",
				"Invalid Phone", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		if (!IsValidAddress(address)) {
			MessageBox::Show(
				"Please enter a clear address (at least 5 characters, must include letters, not repeated characters).",
				"Invalid Address", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		double balance;
		if (!double::TryParse(txtSupplierBalance->Text, balance)) balance = 0;

		try {
			String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
			MySqlConnection^ conn = gcnew MySqlConnection(connString);
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"INSERT INTO suppliers (name, phone, address, company, email, gstin, outstanding_balance) "
				"VALUES (@n, @p, @a, @c, @e, @g, @b)", conn);
			cmd->Parameters->AddWithValue("@n", txtSupplierName->Text->Trim());
			cmd->Parameters->AddWithValue("@p", phone);
			cmd->Parameters->AddWithValue("@a", address);
			cmd->Parameters->AddWithValue("@c", txtSupplierCompany->Text->Trim());
			cmd->Parameters->AddWithValue("@e", txtSupplierEmail->Text->Trim());
			cmd->Parameters->AddWithValue("@g", txtSupplierGSTIN->Text->Trim());
			cmd->Parameters->AddWithValue("@b", balance);
			conn->Open();
			cmd->ExecuteNonQuery();
			conn->Close();
			MessageBox::Show("Supplier added successfully!", "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
			txtSupplierName->Text = ""; txtSupplierPhone->Text = ""; txtSupplierAddress->Text = "";
			txtSupplierCompany->Text = ""; txtSupplierEmail->Text = ""; txtSupplierGSTIN->Text = ""; txtSupplierBalance->Text = "";
			LoadSuppliers();
		}
		catch (Exception^ ex) { MessageBox::Show("Error: " + ex->Message); }
	}

	private: System::Void btnDeleteSupplier_Click(System::Object^ sender, System::EventArgs^ e) {
		if (dgvSuppliers->SelectedRows->Count > 0) {
			String^ selectedId = dgvSuppliers->CurrentRow->Cells["id"]->Value->ToString();
			System::Windows::Forms::DialogResult result = MessageBox::Show("Delete this supplier?",
				"Confirm Delete", MessageBoxButtons::YesNo, MessageBoxIcon::Warning);
			if (result == System::Windows::Forms::DialogResult::Yes) {
				try {
					String^ connString = "datasource=localhost;port=3306;username=root;password=;database=pharmacy_db";
					MySqlConnection^ conn = gcnew MySqlConnection(connString);
					conn->Open();
					MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM suppliers WHERE id = " + selectedId, conn);
					cmd->ExecuteNonQuery();
					conn->Close();
					MessageBox::Show("Deleted successfully!", "Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
					LoadSuppliers();
				}
				catch (Exception^ ex) { MessageBox::Show("Error: " + ex->Message); }
			}
		}
		else { MessageBox::Show("Please select a supplier first.", "Select Row", MessageBoxButtons::OK, MessageBoxIcon::Information); }
	}
	private: System::Void btnManageUsers_Click(
		System::Object^ sender,
		System::EventArgs^ e)
	{
		if (userRole != "Admin")
		{
			MessageBox::Show(
				"You do not have permission to access Manage Users.",
				"Access Denied",
				MessageBoxButtons::OK,
				MessageBoxIcon::Warning
			);

			return;
		}

		ManageUsers^ form = gcnew ManageUsers();
		form->ShowDialog();
	}
	};
}
