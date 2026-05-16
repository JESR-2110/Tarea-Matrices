#pragma once
#include <iostream>
#include <stdexcept>

using std::runtime_error;
using std::cout;
using std::endl;

template <typename E>
class Matrix {
private:
	int rows;
	int columns;
	E** matrix;

public:
	Matrix(int rows, int columns) {
		if (rows <= 0 || columns <= 0) {
			throw runtime_error("Number of rows and columns must be greater than zero.");
		}
		this->rows = rows;
		this->columns = columns;
		matrix = new E * [rows];
		for (int i = 0; i < rows; i++) {
			matrix[i] = new E[columns];
			for (int j = 0; j < columns; j++) {
				matrix[i][j] = 0;
			}
		}
	}

	~Matrix() {
		for (int i = 0; i < rows; i++) {
			delete[] matrix[i];
		}
		delete[] matrix;
	}
	E getValue(int row, int column) {
		if (row < 0 || row >= rows) {
			throw runtime_error("Invalid row.");
		}
		if (column < 0 || column >= columns) {
			throw runtime_error("Invalid column.");
		}
		return matrix[row][column];
	}

	void setValue(int row, int column, E value) {
		if (row < 0 || row >= rows) {
			throw runtime_error("Invalid row.");
		}
		if (column < 0 || column >= columns) {
			throw runtime_error("Invalid column.");
		}
		matrix[row][column] = value;
	}
	int getRows() {
		return rows;
	}

	int getColumns() {
		return columns;
	}

	void setAll(E value) {
		for (int r = 0; r < rows; r++) {
			for (int c = 0; c < columns; c++) {
				matrix[r][c] = value;
			}
		}
	}

	void transpose() {
		E** transposeMatrix = new E * [columns];
		for (int i = 0; i < columns; i++) {
			transposeMatrix[i] = new E[rows];
		}

		for (int r = 0; r < rows; r++) {
			for (int c = 0; c < columns; c++) {
				transposeMatrix[c][r] = matrix[r][c];
			}
		}

		for (int i = 0; i < rows; i++) {
			delete[] matrix[i];
		}
		delete[] matrix;

		matrix = transposeMatrix;
		int r = rows;
		rows = columns;
		columns = r;
	}

	void addRow(E value) {
		E** newMatrix = new E * [rows + 1];
		for (int i = 0; i < rows; i++) {
			newMatrix[i] = matrix[i];
		}

		newMatrix[rows] = new E[columns];
		for (int c = 0; c < columns; c++) {
			newMatrix[rows][c] = value;
		}
		delete[] matrix;
		matrix = newMatrix;

		rows++;
	}

	void addColumn(E value) {
		transpose();
		addRow(value);
		transpose();
	}

	void removeRow(int row) {
		if (row < 0 || row >= rows) {
			throw runtime_error("Invalid row.");
		}
		if (rows == 1) {
			throw runtime_error("Cannot remove the only remaining row.");
		}

		delete[] matrix[row];

		E** newMatrix = new E * [rows - 1];

		for (int i = 0; i < row; i++) {
			newMatrix[i] = matrix[i];
		}

		for (int i = row + 1; i < rows; i++) {
			newMatrix[i - 1] = matrix[i];
		}

		delete[] matrix;
		matrix = newMatrix;
		rows--;
	}

	void removeColumn(int col) {
		if (col < 0 || col >= columns) {
			throw runtime_error("Invalid column.");
		}
		if (columns == 1) {
			throw runtime_error("Cannot remove the only remaining column.");
		}
		transpose();
		removeRow(col);
		transpose();
	}

	void print() {
		for (int r = 0; r < rows; r++) {
			for (int c = 0; c < columns; c++) {
				cout << matrix[r][c];
				if (c < columns - 1) cout << "\t";
			}
			cout << endl;
		}
	}


};
