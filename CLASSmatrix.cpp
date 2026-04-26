#include<iostream>
#include<vector>
using namespace std;

class matrix {
public:
	int rows, cols;
	vector<vector <float>> matr;


	//конструктор
	matrix(int r = 0, int c = 0, bool bul = false) : rows(r), cols(c) {
		matr.resize(rows, vector<float>(c));
		if (bul) {
			for (int i = 0; i < r; i++) {
				for (int j = 0; j < c; j++) {
					cout << "Введите [" << i + 1 << "][" << j + 1 << "] элемент: " << endl;
					cin >> matr[i][j];
				}
			}
		}
	}


	//перегрузка +
	matrix operator +(matrix& x) const {
		if (rows != x.rows || cols != x.cols) {
			throw invalid_argument("Нельзя такие матрицы складывать!");
		}
		for (int i = 0; i < x.rows; i++) {
			for (int j = 0; j < x.cols; j++) {
				x.matr[i][j] = x.matr[i][j] + matr[i][j];
			}
		}
		return x;
	}


	//транспонирование
	matrix T() {
		matrix result(cols, rows, false);
		for (int i = 0; i < cols; i++) {
			for (int j = 0; j < rows; j++) {
				result.matr[i][j] = matr[j][i];
			}
		}
		return result;
	}

	//перегрузка <<
	friend ostream& operator<<(ostream& c, const matrix& lol) {
		for (size_t i = 0; i < lol.rows; ++i) {
			for (size_t j = 0; j < lol.cols; ++j) {
				c << lol.matr[i][j] << " ";
			}
			c << "\n";
		}
		return c;
	}


	//перегрузка >>
	friend istream& operator>>(istream& is, matrix& m) {
		cout << "Введите количество строк и столбцов: ";
		int r, c;
		is >> r >> c;
		m.rows = r; m.cols = c;
		m.matr.resize(r, vector<float>(c));
		for (int i = 0; i < r; i++) {
			for (int j = 0; j < c; j++) {
				cout << "Введите [" << i + 1 << "][" << j + 1 << "] элемент: " << endl;
				is >> m.matr[i][j];
			}
		}
		return is;
	}

	//определитель
	double determine() const {
		if (rows != cols) {
			cout << "Определитель можно вычислить только для квадратной матрицы!" << endl;
		}
		return calculateDet(*this);
	}

	//перегрузка *

	matrix operator *(matrix& a) const {
		if (cols != a.rows) {
			throw invalid_argument("Я не могу перемножить такие матрицы");
		}
		matrix result(rows, a.cols, false);
		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < a.cols; j++) {
				for (int k = 0; k < cols; k++) {
					result.matr[i][j] += matr[i][k] * a.matr[k][j];
				}
			}
		}
		return result;
	}
	matrix operator *(double a) const {
		matrix result(rows, cols, false);
		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < cols; j++) {
				result.matr[i][j] += a * matr[i][j];
			}
		}
		return result;
	}
private:
	static double calculateDet(const matrix& m) {
		if (m.rows == 1) return m.matr[0][0];
		if (m.rows == 2) {
			return m.matr[0][0] * m.matr[1][1] - m.matr[0][1] * m.matr[1][0];
		}

		double det = 0;
		int sign = 1;
		for (int j = 0; j < m.cols; ++j) {
			matrix sub(m.rows - 1, m.cols - 1, false);
			for (int i = 1; i < m.rows; ++i) {
				int subCol = 0;
				for (int k = 0; k < m.cols; ++k) {
					if (k == j) continue;
					sub.matr[i - 1][subCol++] = m.matr[i][k];
				}
			}
			det += sign * m.matr[0][j] * calculateDet(sub);
			sign *= -1;
		}
		return det;
	}
};

template <class T1, class T2>
matrix P(T1 a, T2 b) {
	return a * b;
}

int main() {
	setlocale(LC_ALL, "RUS");
	int variant, d = 1;
	matrix m0;
	cin >> m0;
	while (d == 1) {
		cout << "0. Транспонировать матрицу" << endl;
		cout << "1. Найти определитель матрицы" << endl;
		cout << "2. Найти обратную матрицу" << endl;
		cout << "3. Умножить матрицу на число" << endl;
		cout << "4. Перемножить две матрицы" << endl;
		cout << "5. Сложить две матрицы" << endl;
		cout << "6. Решить систему методом Крамера" << endl;
		cout << "7. Решить систему методом Гаусса" << endl;

		cout << "Что вы желаете сделать? (0, 1, 2, 3, 4, 5, 6, 7) :  ";
		cin >> variant;
		if (variant == 0) {
			matrix m1 = m0.T();
			m0 = m1;
			cout << "Ваш результат: \n";
			cout << m1 << "\n";
		}
		else if (variant == 1) {
			double det = m0.determine();
			cout << "Определитель равен: " << det << endl;
		}
		else if (variant == 2) {
			// Проверка на квадратность
			if (m0.rows != m0.cols) {
				cout << "Матрица должна быть квадратной!\n";
				system("pause");
				return 0;
			}

			int n = m0.rows;
			matrix B(n, 2 * n, false); // Расширенная матрица

			// Заполнение расширенной матрицы
			for (int i = 0; i < n; i++) {
				for (int j = 0; j < n; j++) {
					B.matr[i][j] = m0.matr[i][j];
				}
				// Добавляем единичную матрицу справа
				B.matr[i][i + n] = 1;
			}

			for (int i = 0; i < n; i++) {
				// Поиск ведущего элемента
				int pivot = i;
				for (int j = i; j < n; j++) {
					if (abs(B.matr[j][i]) > abs(B.matr[pivot][i])) {
						pivot = j;
					}
				}

				if (abs(B.matr[pivot][i]) < 0.1) {
					cout << "Матрица вырождена, обратной не существует!\n";
					system("pause");
					return 0;
				}

				// Обмен строк
				if (pivot != i) {
					swap(B.matr[i], B.matr[pivot]);
				}

				// Нормализация текущей строки
				float div = B.matr[i][i];
				for (int j = 0; j < 2 * n; j++) {
					B.matr[i][j] /= div;
				}

				// Обнуление столбца в других строках
				for (int k = 0; k < n; k++) {
					if (k != i) {
						float factor = B.matr[k][i];
						for (int j = 0; j < 2 * n; j++) {
							B.matr[k][j] -= factor * B.matr[i][j];
						}
					}
				}
			}

			// Извлечение обратной матрицы из расширенной
			for (int i = 0; i < n; i++) {
				for (int j = 0; j < n; j++) {
					m0.matr[i][j] = B.matr[i][j + n];
				}
			}

			cout << "Обратная матрица:\n" << m0;
		}
		else if (variant == 3) {
			float skal;
			cout << "Введите число: " << endl;
			cin >> skal;
			m0 = P(m0, skal);
			cout << "Ваш результат: \n" << m0;
		}
		else if (variant == 4) {
			matrix m1;
			cout << "ВТОРАЯ МАТРИЦА" << endl;
			cin >> m1;
			m0 = P(m0, m1);
			cout << "Ваш результат: \n" << m0;
		}
		else if (variant == 5) {
			matrix m1;
			cout << "ВТОРАЯ МАТРИЦА" << endl;
			cin >> m1;
			m0 = m0 + m1;
			cout << "Ваш результат: \n" << m0;
		}
		else if (variant == 6) {
			// Ввод матрицы коэффициентов
			int n = m0.rows;

			// Проверка на квадратность
			if (m0.cols != n) {
				cout << "Матрица коэффициентов должна быть квадратной!\n";
				system("pause");
				return 0;
			}

			// Ввод вектора B
			vector<float> B(n);
			cout << "Введите элементы вектора свободных членов (" << n << " элементов):\n";
			for (int i = 0; i < n; ++i) {
				cin >> B[i];
			}

			// Вычисление общего определителя
			double generalDet = m0.determine();
			if (generalDet == 0) {
				cout << "Система не имеет единственного решения!\n";
				system("pause");
				return 0;
			}

			vector<float> ans(n);
			for (int k = 0; k < n; ++k) {
				matrix modified = m0; // Копируем матрицу
				for (int i = 0; i < n; ++i) {
					modified.matr[i][k] = B[i]; // Заменяем столбец
				}
				double det_k = modified.determine();
				ans[k] = det_k / generalDet;
			}

			cout << "Решение системы методом Крамера:\n";
			for (int i = 0; i < n; ++i) {
				cout << "x" << i + 1 << " = " << ans[i] << "\n";
			}

		}
		else if (variant == 7) {
			int n = m0.rows;
			vector <float> x(n);
			float koef, det = 1, y = 0;
			for (int i = 0; i < n; i++) {
				for (int j = i + 1; j < n; j++) {
					koef = m0.matr[j][i] / m0.matr[i][i];
					for (int k = i; k < n + 1; k++) {
						m0.matr[j][k] -= m0.matr[i][k] * koef;
					}
				}
			}
			x[n - 1] = m0.matr[n - 1][n] / m0.matr[n - 1][n - 1];
			for (int i = n - 2; i >= 0; i--) {
				y = 0;
				for (int j = n - 1; j > i; j--) {
					y += m0.matr[i][j] * x[j];
				}
				x[i] = (m0.matr[i][n] - y) / m0.matr[i][i];
			}
			cout << "Ответ: ";
			for (int i = 0; i < n; i++) {
				cout << "x" << i << " = " << x[i] << "; ";
			}
			cout << endl;
		}


		cout << "Продолжить (1 - да, 0 - нет) ?" << endl;
		cin >> d;
	}



	system("pause");
	return 0;
}
