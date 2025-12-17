#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QVector>

// Menggunakan struct C++ dengan QString agar kompatibel dengan Qt
struct Restaurant {
    QString name;
    QString city;
    int cost_2;
    QString currency;
    int price_range;
    double rating;
    QString rating_text;
    int votes;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void loadData();    // Pengganti Case 1 (Otomatis load atau via tombol)
    void searchData();  // Pengganti Case 2
    void sortData();    // Pengganti Case 3
    void exportData();  // Pengganti Case 4

private:
    // UI Elements (Kita buat lewat code agar Anda tidak perlu drag-drop di Designer dulu)
    QWidget *centralWidget;
    QTableWidget *tableWidget;
    QLineEdit *searchInput;
    QComboBox *searchColumnBox;
    QPushButton *searchButton;
    QComboBox *sortColumnBox;
    QComboBox *sortOrderBox;
    QPushButton *sortButton;
    QPushButton *exportButton;
    QPushButton *loadButton;

    // Data Storage
    QVector<Restaurant> restaurantList; // Pengganti array restaurant[9000]

    // Helper Functions
    void setupUI();
    void displayData(const QVector<Restaurant> &data);
};

#endif // MAINWINDOW_H
