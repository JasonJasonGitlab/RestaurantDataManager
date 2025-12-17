#include "mainwindow.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QFileDialog>
#include <QHeaderView>
#include <algorithm> // Untuk std::sort

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();

    // Opsional: Langsung load data saat aplikasi buka
    // loadData();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI() {
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // --- Bagian Kontrol Atas (Search & Sort) ---
    QHBoxLayout *controlLayout = new QHBoxLayout();

    // Load Button
    loadButton = new QPushButton("Load CSV", this);
    connect(loadButton, &QPushButton::clicked, this, &MainWindow::loadData);
    controlLayout->addWidget(loadButton);

    // Search Controls
    controlLayout->addWidget(new QLabel("Search:"));
    searchInput = new QLineEdit(this);
    searchInput->setPlaceholderText("Query...");
    controlLayout->addWidget(searchInput);

    searchColumnBox = new QComboBox(this);
    searchColumnBox->addItems({"Restaurant Name", "City", "Currency", "Rating Text"});
    controlLayout->addWidget(searchColumnBox);

    searchButton = new QPushButton("Find", this);
    connect(searchButton, &QPushButton::clicked, this, &MainWindow::searchData);
    controlLayout->addWidget(searchButton);

    // Sort Controls
    controlLayout->addWidget(new QLabel("| Sort:"));
    sortColumnBox = new QComboBox(this);
    sortColumnBox->addItems({"Restaurant Name", "Cost for two", "Rating", "Votes"});
    controlLayout->addWidget(sortColumnBox);

    sortOrderBox = new QComboBox(this);
    sortOrderBox->addItems({"Ascending", "Descending"});
    controlLayout->addWidget(sortOrderBox);

    sortButton = new QPushButton("Sort", this);
    connect(sortButton, &QPushButton::clicked, this, &MainWindow::sortData);
    controlLayout->addWidget(sortButton);

    // Export
    exportButton = new QPushButton("Export", this);
    connect(exportButton, &QPushButton::clicked, this, &MainWindow::exportData);
    controlLayout->addWidget(exportButton);

    mainLayout->addLayout(controlLayout);

    // --- Bagian Tabel (Display Data) ---
    tableWidget = new QTableWidget(this);
    tableWidget->setColumnCount(8);
    tableWidget->setHorizontalHeaderLabels({"Name", "City", "Cost(2)", "Currency", "Price Range", "Rating", "Text", "Votes"});
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    mainLayout->addWidget(tableWidget);

    resize(1200, 600); // Ukuran awal window
    setWindowTitle("Restaurant Data Manager (Qt Version)");
}

void MainWindow::loadData() {
    // Membuka dialog file agar user bisa memilih file (lebih fleksibel dari hardcode)
    QString fileName = QFileDialog::getOpenFileName(this, "Open CSV", "", "CSV Files (*.csv)");
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Cannot open file!");
        return;
    }

    restaurantList.clear();
    QTextStream in(&file);

    // Skip header line
    if (!in.atEnd()) in.readLine();

    while (!in.atEnd()) {
        QString line = in.readLine();
        // Asumsi CSV dipisah koma. Hati-hati jika ada koma di dalam nama restoran.
        // Untuk case study sederhana, split(',') biasanya cukup.
        QStringList parts = line.split(',');

        if (parts.size() >= 8) {
            Restaurant r;
            r.name = parts[0];
            r.city = parts[1];
            r.cost_2 = parts[2].toInt();
            r.currency = parts[3];
            r.price_range = parts[4].toInt();
            r.rating = parts[5].toDouble();
            r.rating_text = parts[6];
            r.votes = parts[7].toInt();
            restaurantList.append(r);
        }
    }
    file.close();
    displayData(restaurantList); // Tampilkan semua data setelah load
    QMessageBox::information(this, "Success", "Data Loaded: " + QString::number(restaurantList.size()) + " rows.");
}

void MainWindow::displayData(const QVector<Restaurant> &data) {
    tableWidget->setRowCount(0); // Reset tabel

    // Batasi display agar aplikasi tidak berat jika datanya ribuan (opsional)
    // int limit = std::min((int)data.size(), 100);
    int limit = data.size();

    tableWidget->setRowCount(limit);

    for (int i = 0; i < limit; ++i) {
        tableWidget->setItem(i, 0, new QTableWidgetItem(data[i].name));
        tableWidget->setItem(i, 1, new QTableWidgetItem(data[i].city));
        tableWidget->setItem(i, 2, new QTableWidgetItem(QString::number(data[i].cost_2)));
        tableWidget->setItem(i, 3, new QTableWidgetItem(data[i].currency));
        tableWidget->setItem(i, 4, new QTableWidgetItem(QString::number(data[i].price_range)));
        tableWidget->setItem(i, 5, new QTableWidgetItem(QString::number(data[i].rating)));
        tableWidget->setItem(i, 6, new QTableWidgetItem(data[i].rating_text));
        tableWidget->setItem(i, 7, new QTableWidgetItem(QString::number(data[i].votes)));
    }
}

void MainWindow::searchData() {
    QString query = searchInput->text().toLower();
    QString column = searchColumnBox->currentText();
    QVector<Restaurant> result;

    if (query.isEmpty()) {
        displayData(restaurantList); // Jika kosong, tampilkan semua
        return;
    }

    for (const auto &r : restaurantList) {
        bool match = false;
        if (column == "Restaurant Name" && r.name.toLower().contains(query)) match = true;
        else if (column == "City" && r.city.toLower().contains(query)) match = true;
        else if (column == "Currency" && r.currency.toLower().contains(query)) match = true;
        else if (column == "Rating Text" && r.rating_text.toLower().contains(query)) match = true;

        if (match) {
            result.append(r);
        }
    }

    displayData(result);
    if (result.isEmpty()) QMessageBox::information(this, "Search", "Data Not Found!");
}

void MainWindow::sortData() {
    QString column = sortColumnBox->currentText();
    bool ascending = (sortOrderBox->currentText() == "Ascending");

    // Menggunakan std::sort dengan Lambda function (C++ Modern)
    // Ini jauh lebih efisien dan ringkas daripada Bubble Sort manual
    std::sort(restaurantList.begin(), restaurantList.end(), [&](const Restaurant &a, const Restaurant &b) {
        if (column == "Restaurant Name") return ascending ? a.name < b.name : a.name > b.name;
        if (column == "Cost for two") return ascending ? a.cost_2 < b.cost_2 : a.cost_2 > b.cost_2;
        if (column == "Rating") return ascending ? a.rating < b.rating : a.rating > b.rating;
        if (column == "Votes") return ascending ? a.votes < b.votes : a.votes > b.votes;
        return false;
    });

    displayData(restaurantList);
}

void MainWindow::exportData() {
    QString fileName = QFileDialog::getSaveFileName(this, "Save CSV", "", "CSV Files (*.csv)");
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Cannot save file!");
        return;
    }

    QTextStream out(&file);
    out << "Restaurant name,City,Cost for two,Currency,Price range,Rating,Rating text,Votes\n";

    // Export data yang sedang tampil di tabel (bisa jadi hasil search/sort)
    for (int i = 0; i < tableWidget->rowCount(); ++i) {
        out << tableWidget->item(i, 0)->text() << ","
            << tableWidget->item(i, 1)->text() << ","
            << tableWidget->item(i, 2)->text() << ","
            << tableWidget->item(i, 3)->text() << ","
            << tableWidget->item(i, 4)->text() << ","
            << tableWidget->item(i, 5)->text() << ","
            << tableWidget->item(i, 6)->text() << ","
            << tableWidget->item(i, 7)->text() << "\n";
    }

    file.close();
    QMessageBox::information(this, "Success", "Data exported successfully!");
}
