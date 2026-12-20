#pragma once

#include <QMainWindow>
#include "SparseMatrix.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
	Q_OBJECT

public:
	explicit MainWindow(QWidget* parent = nullptr);
	~MainWindow() override;

private slots:
	void on_btnInsert_clicked();
	void on_btnDelete_clicked();
	void on_tableView_cellClicked(int row, int column);

	void on_actionNew_triggered();
	void on_actionSave_triggered();
	void on_actionLoad_triggered();
	void on_actionExit_triggered();
	void on_actionTranspose_triggered();
	void on_actionScalar_triggered();
	void on_actionAddFile_triggered();
	void on_actionSubtractFile_triggered();
	void on_actionMultiplyFile_triggered();
	void on_actionClear_triggered();
	void on_actionMemory_triggered();

private:
	void setCellVisual(int row, int column, int value);
	void rebuildTable();
	void refreshViews();
	void replaceMatrix(SparseMatrix* newMatrix);
	SparseMatrix* loadSecondMatrix(const QString& dialogTitle);

	Ui::MainWindow* ui;
	SparseMatrix* matrix;
};
