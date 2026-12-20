#include "MainWindow.h"
#include "ui_MainWindow.h"

#include <QFileDialog>
#include <QHeaderView>
#include <QInputDialog>
#include <QMessageBox>
#include <QTableWidgetItem>

MainWindow::MainWindow(QWidget* parent)
	: QMainWindow(parent), ui(new Ui::MainWindow), matrix(nullptr)
{
	ui->setupUi(this);
	matrix = new SparseMatrix(ui->tableView->rowCount(), ui->tableView->columnCount());
	rebuildTable();
}

MainWindow::~MainWindow()
{
	delete matrix;
	delete ui;
}

void MainWindow::on_btnInsert_clicked()
{
	int row = ui->rowInput->value();
	int column = ui->colInput->value();
	int value = ui->valInput->value();

	matrix->insertElement(row, column, value);
	refreshViews();
}

void MainWindow::on_btnDelete_clicked()
{
	matrix->deleteElement(ui->rowInput->value(), ui->colInput->value());
	refreshViews();
}

void MainWindow::on_tableView_cellClicked(int row, int column)
{
	ui->rowInput->setValue(row);
	ui->colInput->setValue(column);

	int value = matrix->getElement(row, column);
	if (value != 0)
		ui->valInput->setValue(value);
}

void MainWindow::on_actionNew_triggered()
{
	bool accepted = false;
	int rows = QInputDialog::getInt(this, "New Matrix", "Rows:", matrix->getRows(), 1, 60, 1, &accepted);
	if (!accepted)
		return;

	int columns = QInputDialog::getInt(this, "New Matrix", "Columns:", matrix->getCols(), 1, 60, 1, &accepted);
	if (accepted)
		replaceMatrix(new SparseMatrix(rows, columns));
}

void MainWindow::on_actionSave_triggered()
{
	QString path = QFileDialog::getSaveFileName(this, "Save matrix", "matrix.txt",
												"Matrix files (*.txt);;All files (*)");
	if (path.isEmpty())
		return;

	if (matrix->saveToFile(path.toStdString()))
		ui->statusBar->showMessage("Saved " + path);
	else
		QMessageBox::warning(this, "Save", "Could not write " + path);
}

void MainWindow::on_actionLoad_triggered()
{
	QString path = QFileDialog::getOpenFileName(this, "Load matrix", QString(),
												"Matrix files (*.txt);;All files (*)");
	if (path.isEmpty())
		return;

	SparseMatrix* loadedMatrix = SparseMatrix::loadFromFile(path.toStdString());
	if (!loadedMatrix) {
		QMessageBox::warning(this, "Load", "Not a valid matrix file:\n" + path);
		return;
	}

	replaceMatrix(loadedMatrix);
	ui->statusBar->showMessage("Loaded " + path);
}

void MainWindow::on_actionExit_triggered()
{
	close();
}

void MainWindow::on_actionTranspose_triggered()
{
	replaceMatrix(matrix->transposeMatrix());
	ui->statusBar->showMessage("Transposed");
}

void MainWindow::on_actionScalar_triggered()
{
	bool accepted = false;
	int value = QInputDialog::getInt(this, "Scalar Multiply", "Multiply every entry by k:",
									 2, -999, 999, 1, &accepted);
	if (!accepted)
		return;

	replaceMatrix(matrix->scalarMultiply(value));
	ui->statusBar->showMessage(QString("Multiplied by %1").arg(value));
}

void MainWindow::on_actionAddFile_triggered()
{
	SparseMatrix* otherMatrix = loadSecondMatrix("Add matrix from file");
	if (!otherMatrix)
		return;

	SparseMatrix* result = matrix->addMatrices(otherMatrix);
	if (!result)
		QMessageBox::warning(this, "Add", "Dimension mismatch: both matrices must be the same size.");
	else {
		replaceMatrix(result);
		ui->statusBar->showMessage("Added matrix from file");
	}
	delete otherMatrix;
}

void MainWindow::on_actionSubtractFile_triggered()
{
	SparseMatrix* otherMatrix = loadSecondMatrix("Subtract matrix from file");
	if (!otherMatrix)
		return;

	SparseMatrix* result = matrix->subtractMatrices(otherMatrix);
	if (!result)
		QMessageBox::warning(this, "Subtract", "Dimension mismatch: both matrices must be the same size.");
	else {
		replaceMatrix(result);
		ui->statusBar->showMessage("Subtracted matrix from file");
	}
	delete otherMatrix;
}

void MainWindow::on_actionMultiplyFile_triggered()
{
	SparseMatrix* otherMatrix = loadSecondMatrix("Multiply by matrix from file");
	if (!otherMatrix)
		return;

	SparseMatrix* result = matrix->multiplyMatrices(otherMatrix);
	if (!result)
		QMessageBox::warning(this, "Multiply",
			QString("Dimension mismatch: this matrix has %1 columns but the file has %2 rows.")
				.arg(matrix->getCols()).arg(otherMatrix->getRows()));
	else {
		replaceMatrix(result);
		ui->statusBar->showMessage("Multiplied by matrix from file");
	}
	delete otherMatrix;
}

void MainWindow::on_actionClear_triggered()
{
	matrix->clearMatrix();
	refreshViews();
}

void MainWindow::on_actionMemory_triggered()
{
	QString report = QString(
		"Dimensions: %1 x %2\n"
		"Non-zero entries (nodes): %3\n"
		"Sparsity: %4 %\n\n"
		"Dense storage:  %5 bytes  (rows x cols x sizeof(int))\n"
		"Sparse storage: %6 bytes  (%3 nodes x %7 bytes + %8 lists)\n")
		.arg(matrix->getRows()).arg(matrix->getCols()).arg(matrix->getCount())
		.arg(matrix->sparsityPercent(), 0, 'f', 2)
		.arg(static_cast<qulonglong>(matrix->denseMemoryBytes()))
		.arg(static_cast<qulonglong>(matrix->sparseMemoryBytes()))
		.arg(static_cast<qulonglong>(sizeof(Node)))
		.arg(matrix->getRows() + matrix->getCols());
	QMessageBox::information(this, "Memory report", report);
}

void MainWindow::setCellVisual(int row, int column, int value)
{
	QTableWidgetItem* item = new QTableWidgetItem(QString::number(value));
	item->setTextAlignment(Qt::AlignCenter);
	if (value != 0) {
		QFont font = item->font();
		font.setBold(true);
		item->setFont(font);
		item->setBackground(QColor(214, 232, 255));
	}
	ui->tableView->setItem(row, column, item);
}

void MainWindow::rebuildTable()
{
	int rows = matrix->getRows();
	int columns = matrix->getCols();

	ui->rowInput->setRange(0, rows - 1);
	ui->colInput->setRange(0, columns - 1);
	ui->tableView->setRowCount(rows);
	ui->tableView->setColumnCount(columns);

	QStringList rowHeaders;
	QStringList columnHeaders;
	for (int row = 0; row < rows; ++row)
		rowHeaders << QString::number(row);
	for (int column = 0; column < columns; ++column)
		columnHeaders << QString::number(column);

	ui->tableView->setVerticalHeaderLabels(rowHeaders);
	ui->tableView->setHorizontalHeaderLabels(columnHeaders);
	ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui->tableView->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

	refreshViews();
}

void MainWindow::refreshViews()
{
	DenseMatrix dense = matrix->sparseToDense();
	for (int row = 0; row < matrix->getRows(); ++row)
		for (int column = 0; column < matrix->getCols(); ++column)
			setCellVisual(row, column, dense[row][column]);

	ui->listDebugView->setPlainText(QString::fromStdString(matrix->describeLists()));
	ui->statsLabel->setText(QString("Matrix: %1 %2 %3 | Nodes: %4")
								.arg(matrix->getRows()).arg(QChar(0x00D7)).arg(matrix->getCols())
								.arg(matrix->getCount()));

	ui->statusBar->showMessage(QString("Memory: %1 Node structs | Sparse %2 B vs Dense %3 B | Sparsity %4% "
									   "| Orthogonal linked list structure synchronized.")
								   .arg(matrix->getCount())
								   .arg(static_cast<qulonglong>(matrix->sparseMemoryBytes()))
								   .arg(static_cast<qulonglong>(matrix->denseMemoryBytes()))
								   .arg(matrix->sparsityPercent(), 0, 'f', 1));
}

void MainWindow::replaceMatrix(SparseMatrix* newMatrix)
{
	if (!newMatrix)
		return;

	delete matrix;
	matrix = newMatrix;
	rebuildTable();
}

SparseMatrix* MainWindow::loadSecondMatrix(const QString& dialogTitle)
{
	QString path = QFileDialog::getOpenFileName(this, dialogTitle, QString(),
												"Matrix files (*.txt);;All files (*)");
	if (path.isEmpty())
		return nullptr;

	SparseMatrix* otherMatrix = SparseMatrix::loadFromFile(path.toStdString());
	if (!otherMatrix)
		QMessageBox::warning(this, dialogTitle, "Not a valid matrix file:\n" + path);
	return otherMatrix;
}
