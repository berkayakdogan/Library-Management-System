#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>

SQLHENV hEnv;
SQLHDBC hDbc;
SQLHSTMT hStmt;
SQLRETURN ret;

void connectDB() {
    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv);
    SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);
    SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc);

    SQLCHAR* connStr = (SQLCHAR*)"DRIVER={SQL Server};SERVER=localhost;DATABASE=KutuphaneDB;Trusted_Connection=yes;";
    
    ret = SQLDriverConnect(hDbc, NULL, connStr, SQL_NTS, NULL, 0, NULL, SQL_DRIVER_NOPROMPT);

    if (SQL_SUCCEEDED(ret)) {
        printf("Veritabani baglantisi basarili.\n");
    } else {
        printf("Baglanti hatasi.\n");
        exit(1);
    }
}

void ekle() {
    char ad[100], yazar[100];
    int yil;
    char query[500];

    printf("Kitap Adi: ");
    fflush(stdin);
    gets(ad); 

    printf("Yazar: ");
    gets(yazar);

    printf("Yil: ");
    scanf("%d", &yil);

    sprintf(query, "INSERT INTO Kitaplar (Ad, Yazar, Yil) VALUES ('%s', '%s', %d)", ad, yazar, yil);

    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);
    ret = SQLExecDirect(hStmt, (SQLCHAR*)query, SQL_NTS);

    if (SQL_SUCCEEDED(ret)) {
        printf("Kayit eklendi.\n");
    } else {
        printf("Ekleme basarisiz.\n");
    }
    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
}

void listele() {
    char ad[100], yazar[100];
    int id, yil;
    SQLLEN len;

    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);
    SQLExecDirect(hStmt, (SQLCHAR*)"SELECT * FROM Kitaplar", SQL_NTS);

    printf("\nID\tKitap Adi\t\tYazar\t\tYil\n");
    printf("----------------------------------------------------------\n");

    while (SQLFetch(hStmt) == SQL_SUCCESS) {
        SQLGetData(hStmt, 1, SQL_C_LONG, &id, 0, &len);
        SQLGetData(hStmt, 2, SQL_C_CHAR, ad, sizeof(ad), &len);
        SQLGetData(hStmt, 3, SQL_C_CHAR, yazar, sizeof(yazar), &len);
        SQLGetData(hStmt, 4, SQL_C_LONG, &yil, 0, &len);

        printf("%d\t%-20s\t%-15s\t%d\n", id, ad, yazar, yil);
    }
    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
}

void sil() {
    int id;
    char query[100];

    printf("Silinecek ID: ");
    scanf("%d", &id);

    sprintf(query, "DELETE FROM Kitaplar WHERE ID=%d", id);

    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);
    ret = SQLExecDirect(hStmt, (SQLCHAR*)query, SQL_NTS);

    if (SQL_SUCCEEDED(ret)) {
        printf("Kayit silindi.\n");
    } else {
        printf("Silme hatasi.\n");
    }
    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
}

int main() {
    int secim;
    connectDB();

    while (1) {
        printf("\n1. Ekle\n2. Listele\n3. Sil\n4. Cikis\nSecim: ");
        scanf("%d", &secim);

        switch (secim) {
            case 1: ekle(); break;
            case 2: listele(); break;
            case 3: sil(); break;
            case 4: 
                SQLDisconnect(hDbc);
                SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
                SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
                return 0;
        }
    }
    return 0;
}