#include <locale.h>
#include <wchar.h>
#include <stdio.h>
#include <windows.h>
#include <conio.h>
#include <stdlib.h>

#pragma warning(disable: 4996)

const int MAX_STR_LEN = 100;

int m_strlen(wchar_t* str) {
	int len = 0;
	while (str[len] != '\0')
		len++;
	return len;
}

void m_strcopy(wchar_t* dest, wchar_t* src) {
	int i = 0;
	while (src[i] != '\0') {
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
}

bool m_streq(wchar_t* str1, wchar_t* str2) {
	int i = 0;
	while (str1[i] != '\0' && str2[i] != '\0') {
		if (str1[i] != str2[i])
			return false;
		i++;
	}
	return str1[i] == str2[i];
}

bool readLine(wchar_t* dest, int size) {
	if (fgetws(dest, size, stdin) == NULL) {
		dest[0] = '\0';
		return false;
	}

	int len = m_strlen(dest);

	if (len > 0 && dest[len - 1] == '\n') {
		dest[len - 1] = '\0';
		return true;
	}

	int c = getchar();

	if (c == '\n' || c == EOF) {
		return true;
	}
	while (c != '\n' && c != EOF) {
		c = getchar();
	}
	wprintf(L"строка слишком длинная, сохранены первые %d символов. \n", size - 1);
	return true;
}

int readInt() {
	wchar_t buffer[MAX_STR_LEN];
	int value = 0;
	while (true) {
		if (!readLine(buffer, MAX_STR_LEN))
			return 0;
		if (swscanf(buffer, L"%d", &value) == 1)
			return value;
		wprintf(L"ошибка ввода. Введите число: ");
	}
}

struct Row {
	wchar_t** data;

	void init(int colCount) {
		data = new wchar_t* [colCount];
		for (int i = 0; i < colCount; i++) {
			data[i] = new wchar_t[MAX_STR_LEN];
		}
	}

	void free(int colCount) {
		for (int i = 0; i < colCount; i++) {
			delete[] data[i];
		}
		delete[] data;
	}
};

struct Table {
	wchar_t name[MAX_STR_LEN];
	int colCount;
	wchar_t** columns;

	Row* rows;
	int rowCount;
	int rowCapacity;
};

void tableInit(Table* t, wchar_t* tableName, int tableColCount) {
	m_strcopy(t->name, tableName);
	t->colCount = tableColCount > 0 ? tableColCount : 0;
	if (t->colCount > 0)
		t->columns = new wchar_t* [t->colCount];
	else
		t->columns = 0;
	for (int i = 0; i < t->colCount; i++) {
		t->columns[i] = new wchar_t[MAX_STR_LEN];
		t->columns[i][0] = '\0';
	}

	t->rowCount = 0;
	t->rowCapacity = 2;
	t->rows = new Row[t->rowCapacity];
}

void tableAddRow(Table* t, wchar_t** values) {
	if (t->colCount <= 0)
		return;

	if (t->rowCount >= t->rowCapacity) {
		t->rowCapacity *= 2;
		Row* newRows = new Row[t->rowCapacity];

		for (int i = 0; i < t->rowCount; i++) {
			newRows[i] = t->rows[i];
		}

		delete[] t->rows;
		t->rows = newRows;
	}

	t->rows[t->rowCount].data = new wchar_t* [t->colCount];

	for (int i = 0; i < t->colCount; i++) {
		t->rows[t->rowCount].data[i] = new wchar_t[MAX_STR_LEN];
		m_strcopy(t->rows[t->rowCount].data[i], values[i]);
	}
	t->rowCount++;
}

void tableClearRows(Table* t) {
	for (int i = 0; i < t->rowCount; i++) {
		for (int j = 0; j < t->rowCount; j++) {
			delete[] t->rows[i].data[j];
		}
		delete[] t->rows[i].data;
	}
	t->rowCount = 0;
}

void tableFreeMemory(Table* t) {
	tableClearRows(t);
	delete[] t->rows;

	for (int i = 0; i < t->colCount; i++) {
		delete[] t->columns[i];
	}
	delete[] t->columns;
}

struct Database {
	Table* tables;
	int tableCount;
	int tableCapacity;
};

void databaseInit(Database* db) {
	db->tableCapacity = 2;
	db->tableCount = 0;
	db->tables = new Table[db->tableCapacity];
}

void databaseAddTable(Database* db, Table* table) {
	if (db->tableCount >= db->tableCapacity) {
		db->tableCapacity *= 2;
		Table* newTables = new Table[db->tableCapacity];

		for (int i = 0; i < db->tableCount; i++) {
			newTables[i] = db->tables[i];
		}

		delete[] db->tables;
		db->tables = newTables;
	}
	db->tables[db->tableCount] = *table;
	db->tableCount++;
}

void databaseRemoveTable(Database* db, int index) {
	if (index < 0 || index >= db->tableCount)
		return;

	tableFreeMemory(&db->tables[index]);

	for (int i = index; i < db->tableCount - 1; i++) {
		db->tables[i] = db->tables[i + 1];
	}
	db->tableCount--;
}

void databaseFreeMemory(Database* db) {
	for (int i = 0; i < db->tableCount; i++) {
		tableFreeMemory(&db->tables[i]);
	}
	delete[] db->tables;
}

void pause() {
	wprintf(L"\nнажмите любую клавишу для продолжения");
	_getch();
}

int runMenu(const wchar_t* title, const wchar_t** items, int itemCount) {
	if (itemCount <= 0) {
		system("cls");
		wprintf(L"/////// %s ///////\n\n", title);
		wprintf(L"список пуст. Нажмите на любую клавишу");
		return -1;
	}

	int selected = 0;
	while (true) {
		system("cls");
		wprintf(L"/////// %s ///////\n\n", title);
		for (int i = 0; i < itemCount; i++) {
			if (i == selected) {
				wprintf(L"-> %s\n", items[i]);
			}
			else {
				wprintf(L"   %s\n", items[i]);
			}
		}

		int key = _getch();
		if (key == 224) {
			key = _getch();
			if (key == 72)
				selected = (selected - 1 + itemCount) % itemCount;
			else if (key == 80)
				selected = (selected + 1) % itemCount;
		}
		else if (key == 13)
			return selected;
	}
}

bool chooseTableIndex(Database* db, const wchar_t* title, int* index) {
	const wchar_t** names = new const wchar_t* [db->tableCount];
	for (int i = 0; i < db->tableCount; i++) {
		names[i] = db->tables[i].name;
	}

	*index = runMenu(title, names, db->tableCount);
	delete[] names;
	return *index >= 0 && *index < db->tableCount;
}



void CreateTableDialog(Database* db) {
	wchar_t tableName[MAX_STR_LEN];
	wprintf(L"введите название таблицы: ");
	if (!readLine(tableName, MAX_STR_LEN)) {
		wprintf(L"создание отменено\n");
		pause();
		return;
	}

	int cols = 0;
	wprintf(L"введите количество колонок: ");
	cols = readInt();

	if (cols <= 0) {
		wprintf(L"количество колонок должно быть больше нуля\n");
		pause();
		return;
	}

	Table t;
	tableInit(&t, tableName, cols);

	wprintf(L"\nввод названий колонок\n");
	for (int i = 0; i < cols; i++) {
		wprintf(L"название колонки %ld: ", i + 1);
		if (!readLine(t.columns[i], MAX_STR_LEN)) {
			tableFreeMemory(&t);
			wprintf(L"\nсоздание отменено\n");
			pause();
			return;
		}
	}

	databaseAddTable(db, &t);
	wprintf(L"\nтаблица '%ls' успешно создана\n", tableName);
	pause();
}

void DeleteTableDialog(Database* db) {
	if (db->tableCount == 0) {
		wprintf(L"нет таблиц для удаления\n");
		pause();
		return;
	}

	int index = 0;
	system("cls");

	if (!chooseTableIndex(db, L"выбирите таблицу для удаления", &index)) {
		wprintf(L"удаление отменено\n");
		pause();
		return;
	}

	databaseRemoveTable(db, index);
	wprintf(L"таблица удалена\n");
	pause();
}


void addRowDialog(Table* t) {
	if (t->colCount <= 0) {
		wprintf(L"в таблице нет колонок, добавление невозможно\n");
		pause();
		return;
	}

	wprintf(L"/////// доюавление новой строки ///////\n");
	wchar_t** values = new wchar_t* [t->colCount];

	for (int i = 0; i < t->colCount; i++) {
		values[i] = new wchar_t[MAX_STR_LEN];
		values[i][0] = '\0';
		wprintf(L"%s: ", t->columns[i]);
		if (!readLine(values[i], MAX_STR_LEN)) {
			for (int j = 0; j < t->colCount; j++) {
				delete[] values[j];
			}
			delete[] values;
			wprintf(L"добавление отменено");
			pause();
			return;
		}
	}

	tableAddRow(t, values);
	for (int i = 0; i < t->colCount; i++) {
		delete[] values[i];
	}
	delete[] values;
	wprintf(L"запись добавлена");
	pause();
}

void tablePrintAll(Table* t) {
	wprintf(L"/////// % s ///////\n", t->name);
	if (t->rowCount == 0) {
		wprintf(L"таблица пустая\n");
		return;
	}

	wprintf(L"    ");
	for (int i = 0; i < t->colCount; i++) {
		wprintf(L"%s    | ", t->columns[i]);
	}
	wprintf(L"\n");

	for (int i = 0; i < t->rowCount; i++) {
		wprintf(L"[%d] ", i);
		for (int j = 0; j < t->colCount; j++) {
			wprintf(L"%s    | ", t->rows[i].data[j]);
		}
		wprintf(L"\n");
	}

}

bool tableValidId(Table* t, int id) {
	return id >= 0 && id < t->rowCount;
}

bool readRowId(Table* t, int* id, const wchar_t* title) {
	wprintf(L"%s\n", title);
	wprintf(L"от 0 до %d: ", t->rowCount - 1);
	*id = readInt();

	return tableValidId(t, *id);

}

void tablePrintOneRow(Table* t, int id) {
	if (!tableValidId(t, id)) {
		wprintf(L"неверный ID\n");
		pause();
		return;
	}

	wprintf(L"строка [%d]\n", id);
	for (int i = 0; i < t->colCount; i++)
		wprintf(L"%s: %s\n", t->columns[i], t->rows[id].data[i]);
}

void showOneRowById(Table* t) {
	if (t->rowCount == 0) {
		wprintf(L"таблица пустая\n");
		pause();
		return;
	}

	int id = 0;
	if (readRowId(t, &id, L"введите ID"))
		tablePrintOneRow(t, id);
	else
		wprintf(L"неверный ID\n");
	pause();
}

void tableUpdateRow(Table* t, int id, wchar_t** values) {
	if (!tableValidId(t, id))
		return;
	for (int i = 0; i < t->colCount; i++) {
		m_strcopy(t->rows[id].data[i], values[i]);
	}
}

void updateDialog(Table* t) {
	if (t->rowCount == 0) {
		wprintf(L"Таблица пустая\n");
		pause();
		return;
	}

	int id = 0;

	if (!readRowId(t, &id, L"Введите ID для обновления")) {
		wprintf(L"Неверный ID\n");
		pause();
		return;
	}

	wprintf(L"\nВведите новые значения\n");
	wchar_t** values = new wchar_t* [t->colCount];

	for (int i = 0; i < t->colCount; i++) {
		values[i] = new wchar_t[MAX_STR_LEN];
		values[i][0] = '\0';
		wprintf(L"%s (текущее: %s): ", t->columns[i], t->rows[id].data[i]);

		if (!readLine(values[i], MAX_STR_LEN)) {
			for (int j = 0; j < t->colCount; j++) {
				delete[] values[j];
			}
			delete[] values;
			wprintf(L"Обновление отменено\n");
			pause();
			return;
		}
	}

	tableUpdateRow(t, id, values);

	for (int i = 0; i < t->colCount; i++) {
		delete[] values[i];
	}
	delete[] values;

	wprintf(L"Строка обновлена\n");
	pause();
}

int tableFindByField(Table* t, int colIndex, wchar_t* query) {
	if (colIndex < 0 || colIndex >= t->colCount)
		return -1;
	for (int i = 0; i < t->rowCount; i++) {
		if (m_streq(t->rows[i].data[colIndex], query))
			return i;
	}
	return -1;
}

bool readColumnChoice(Table* t, int* colIndex) {
	*colIndex = runMenu(L"Выберите поле для поиска", (const wchar_t**)t->columns, t->colCount);
	system("cls");
	return *colIndex >= 0 && *colIndex < t->colCount;
}

void searchDialog(Table* t) {
	if (t->rowCount == 0) {
		wprintf(L"Таблица пустая\n");
		pause();
		return;
	}

	if (t->colCount <= 0) {
		wprintf(L"В таблице нет колонок, поиск невозможен\n");
		pause();
		return;
	}

	int colIndex = 0;

	if (!readColumnChoice(t, &colIndex)) {
		wprintf(L"Поле для поиска не выбрано\n");
		pause();
		return;
	}

	wchar_t query[MAX_STR_LEN];
	wprintf(L"Ищем в поле '%s'. Введите значение: ", t->columns[colIndex]);

	if (!readLine(query, MAX_STR_LEN)) {
		wprintf(L"Поиск отменён\n");
		pause();
		return;
	}

	int id = tableFindByField(t, colIndex, query);

	wprintf(L"\nРезультаты поиска:\n");

	if (id < 0)
		wprintf(L"Совпадений не найдено\n");
	else
		tablePrintOneRow(t, id);

	pause();
}

void manageTable(Table* t) {
	const wchar_t* items[] = {
		L"добавить строку",
		L"отобразить список всех строк",
		L"отобразить одну строку по ID",
		L"обновить строку",
		L"искать строку по полю",
		L"очистить таблицу",
		L"назад" };

	while (true) {
		if (feof(stdin))
			break;

		int choice = runMenu(t->name, items, 7);
		system("cls");

		switch (choice) {
		case 0:
			addRowDialog(t);
			break;
		case 1:
			tablePrintAll(t);
			pause();
			break;
		case 2:
			showOneRowById(t);
			break;
		case 3:
			updateDialog(t);
			break;
		case 4:
			searchDialog(t);
			break;
		case 5:
			tableClearRows(t);
			wprintf(L"таблица очищена (строки удалены, структура сохранена)\n");
			pause();
			break;
		case 6:
			return;
		default:
			break;
		}
	}
}

void SelectTableDialog(Database* db) {
	if (db->tableCount == 0) {
		wprintf(L"в бд нет таблиц. Сначала создайте её\n");
		pause();
		return;
	}

	int index = 0;
	if (chooseTableIndex(db, L"выберите таблицу", &index)) {
		manageTable(&db->tables[index]);
	}
}

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	setlocale(LC_ALL, "");
	wchar_t text[100];

	Database db;
	databaseInit(&db);

	const wchar_t* mainMenuItems[] = {
		L"Создать новую таблицу",
		L"Выбрать табицу",
		L"Удалить таблицу",
		L"Выход" };

	while (true) {
		if (feof(stdin))
			break;

		int choice = runMenu(L"главное меню", mainMenuItems, 4);
		system("cls");

		switch (choice) {
		case 0:
			CreateTableDialog(&db);
			break;
		case 1:
			SelectTableDialog(&db);
			break;
		case 2:
			DeleteTableDialog(&db);
			break;
		case 3:
			return 0;
		default:
			break;
		}
	}

	databaseFreeMemory(&db);
	return 0;
}