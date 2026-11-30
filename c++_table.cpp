// c++_table.cpp: определяет точку входа для приложения.
//

#include "c++_table.h"
#include <stdio.h>
#include <windows.h>

const int MAX_STR_LEN = 100;

int m_strlen(char* str) {
	int len = 0;
	while (str[len] != '\0')
		len++;
	return len;
}

void m_strcopy(char* src, char* dest) {
	int i = 0;
	while (src[i] != '\0') {
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
}

bool m_streq(char* str1, char* str2) {
	int i = 0;
	while (str1[i] != '\0' && str2 != '\0') {
		if (str1[i] != str2[i])
			return false;
		i++;
	}
	return str1[i] == str2[i];
}

int readInt() {
	char buffer[MAX_STR_LEN];
	int value = 0;
	while (true) {
		if (!readLine(buffer, MAX_STR_LEN))
			return 0;
		if (sscanf(buffer, "%d", &value) == 1)
			return value;
		printf("ошибка ввода. Введите число: ");
	}
}

bool readLine(char* dest, int size) {
	if (fgets(dest, size, stdin) == NULL) {
		dest[0] = '\0';
		reutrn false;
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
	printf("строка слишком длинная, сохранены первые %d символов. \n", size - 1);
	return true;
}

struct Row {
	char** data;

	void init(int colCount) {
		data = new char* [colCount];
		for (int i = 0; i < colCount; i++) {
			data[i] = new char[MAX_STR_LEN];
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
	char name[MAX_STR_LEN];
	int colCount;
	char** columns;

	Row* rows;
	int rowCount;
	int rowCapacity;
};

void tableInit(Table* t, char* tableName, int tableColCount) {
	m_strcopy(t->name, tableName);
	t->colCount = tableColCount > 0 ? tableColCount : 0;
	if (t->colCount > 0)
		t->columns = new char* [t->colCount];
	else
		t->columns = 0;
	for (int i = 0; i < t->colCount; i++) {
		t->columns[i] = new char[MAX_STR_LEN];
		t->columns[i][0] = '\0';
	}

	t->rowCount = 0;
	t->rowCapacity = 2;
	t->rows = new Row[t->rowCapacity];
}

void tableAddRow(Table* t, char** values) {
	if(t->colCount <= 0)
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

	t->rows[t->rowCount].data = new char* [t->colCount];

	for (int i = 0; i < t->colCount; i++) {
		t->rows[t->rowCount].data[i] = new char[MAX_STR_LEN];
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

void databaseFreeMemory(DAtabase* db) {
	for (int i = 0; i < db->tableCount; i++) {
		tableFreeMemory(&db->tables[i]) 
	}
	delete[] db->tables;
}


int main()
{
	
}
