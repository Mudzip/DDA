// ============================================================
// Judul Program : Visualisasi Algoritma DDA dengan Grid & UI
// Nama File     : main.cpp
// Deskripsi     : Program ini memvisualisasikan cara kerja algoritma
//                 pembentukan garis DDA (Digital Differential Analyzer)
//                 pada grid pixel diskrit menggunakan OpenGL (GLUT).
// ============================================================

#include <GL/glut.h>
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdio>
#include <string>

using namespace std;

// --- KONFIGURASI PROGRAM ---
const int GRID_SIZE = 30;       // Ukuran area Grid (30x30 unit)
const int UI_WIDTH = 18;        // Lebar tambahan area kanan untuk teks tabel
const int DELAY_ANIMASI = 100;  // Kecepatan animasi (milidetik).
                                // Semakin besar angka = semakin lambat.

// Struktur untuk menyimpan data Log Perhitungan (untuk Tabel di layar)
struct LogEntry {
    int step;           // Langkah ke-
    float x, y;         // Koordinat asli (floating point)
    int rX, rY;         // Koordinat hasil pembulatan (integer)
    string lineName;    // Nama garis (misal: "Bawah")
};

// Struktur untuk menyimpan titik pixel yang akan digambar
struct Point {
    int x, y;
};

// --- VARIABEL GLOBAL ---
vector<Point> allPoints;      // Menampung seluruh pixel yang sudah dihitung
vector<LogEntry> allLogs;     // Menampung data perhitungan untuk tabel
int pointsToDraw = 0;         // Counter untuk efek animasi berjalan

// --- FUNGSI PENDUKUNG ---

// Fungsi pembulatan manual (sesuai teori DDA: < 0.5 bulatkan ke bawah)
int round_manual(float n) {
    if (n - (int)n < 0.5) return (int)n;
    return (int)(n + 1);
}

// Fungsi Helper untuk menggambar teks string ke layar OpenGL
void drawText(float x, float y, string text, void* font = GLUT_BITMAP_HELVETICA_12) {
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(font, c);
    }
}

// --- ALGORITMA UTAMA (DDA) ---
// Fungsi ini menghitung koordinat garis dan menyimpannya ke memori
void DDALine(int x0, int y0, int x1, int y1, string namaGaris) {
    // 1. Hitung selisih jarak
    int dx = x1 - x0;
    int dy = y1 - y0;

    // 2. Tentukan jumlah langkah (step) berdasarkan selisih terbesar
    int step = (abs(dx) > abs(dy)) ? abs(dx) : abs(dy);

    // 3. Hitung pertambahan (increment) per langkah
    float x_incr = (float)dx / step;
    float y_incr = (float)dy / step;

    // 4. Inisialisasi koordinat awal
    float x = x0;
    float y = y0;

    // 5. Loop perhitungan DDA
    for (int i = 0; i <= step; i++) {
        int rX = round_manual(x);
        int rY = round_manual(y);

        // Simpan koordinat pixel untuk digambar nanti
        allPoints.push_back({rX, rY});

        // Simpan data perhitungan untuk ditampilkan di Tabel UI
        LogEntry log;
        log.step = i;
        log.x = x;
        log.y = y;
        log.rX = rX;
        log.rY = rY;
        log.lineName = namaGaris;
        allLogs.push_back(log);

        // Update koordinat untuk langkah berikutnya (Rumus Incremental)
        x += x_incr;
        y += y_incr;
    }
}

// --- FUNGSI VISUALISASI ---

// Menggambar garis-garis grid latar belakang
void drawGridLines() {
    glColor3f(0.2, 0.2, 0.2); // Warna abu-abu gelap
    glLineWidth(1.0);
    glBegin(GL_LINES);
    // Loop menggambar garis vertikal & horizontal batas grid
    for (int i = 0; i <= GRID_SIZE; i++) {
        glVertex2f(i, 0); glVertex2f(i, GRID_SIZE);
        glVertex2f(0, i); glVertex2f(GRID_SIZE, i);
    }
    glEnd();

    // Garis pemisah antara Grid (kiri) dan Tabel UI (kanan)
    glColor3f(1.0, 1.0, 1.0);
    glLineWidth(2.0);
    glBegin(GL_LINES);
        glVertex2f(GRID_SIZE + 0.5, 0);
        glVertex2f(GRID_SIZE + 0.5, GRID_SIZE);
    glEnd();
}

// Menggambar satu pixel besar (kotak hijau/merah)
void drawBigPixel(int x, int y) {
    glRectf(x, y, x + 1.0f, y + 1.0f);
}

// Menggambar tampilan antarmuka (Tabel Data) di sebelah kanan
void drawUI() {
    float startX = GRID_SIZE + 1.0;
    float cursorY = GRID_SIZE - 2.0;

    // Judul Tabel
    glColor3f(1.0, 1.0, 0.0); // Kuning
    drawText(startX, GRID_SIZE - 1, "TABEL PERHITUNGAN DDA", GLUT_BITMAP_HELVETICA_18);

    // Header Kolom
    glColor3f(0.8, 0.8, 0.8);
    drawText(startX, cursorY, "Step   |   X   |   Y   | Round");
    cursorY -= 1.0;
    drawText(startX, cursorY, "--------------------------------");
    cursorY -= 1.0;

    // Logika Scrolling: Hanya tampilkan 20 baris terakhir agar muat di layar
    int maxRows = 20;
    int startIndex = 0;
    if (pointsToDraw > maxRows) {
        startIndex = pointsToDraw - maxRows;
    }

    // Loop menampilkan baris data
    for (int i = startIndex; i < pointsToDraw && i < allLogs.size(); i++) {
        LogEntry l = allLogs[i];

        // Highlight baris terakhir dengan warna merah
        if (i == pointsToDraw - 1) glColor3f(1.0, 0.0, 0.0);
        else glColor3f(0.0, 1.0, 0.0);

        char buffer[100];
        sprintf(buffer, " %-3d | %5.2f | %5.2f | (%d, %d)",
                l.step, l.x, l.y, l.rX, l.rY);

        drawText(startX, cursorY, buffer);
        cursorY -= 1.0;
    }

    // Info status di bagian bawah
    if (pointsToDraw > 0 && pointsToDraw <= allLogs.size()) {
        glColor3f(0.5, 0.5, 1.0);
        char infoLine[50];
        sprintf(infoLine, "Sedang menggambar: Sisi %s", allLogs[pointsToDraw-1].lineName.c_str());
        drawText(startX, 1.0, infoLine, GLUT_BITMAP_HELVETICA_18);
    } else if (pointsToDraw > allLogs.size()) {
         glColor3f(0.0, 1.0, 0.0);
         drawText(startX, 1.0, "SELESAI!", GLUT_BITMAP_HELVETICA_18);
    }
}

// Fungsi Display Utama OpenGL
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // 1. Gambar Grid & Pixel (Area Kiri)
    drawGridLines();

    // Gambar pixel hijau (jejak)
    glColor3f(0.0, 1.0, 0.0);
    for (int i = 0; i < pointsToDraw && i < allPoints.size(); i++) {
        drawBigPixel(allPoints[i].x, allPoints[i].y);
    }

    // Gambar pixel merah (kepala/posisi saat ini)
    if (pointsToDraw > 0 && pointsToDraw <= allPoints.size()) {
        glColor3f(1.0, 0.0, 0.0);
        Point p = allPoints[pointsToDraw - 1];
        drawBigPixel(p.x, p.y);
    }

    // Gambar garis referensi (garis tipis abu-abu di tengah)
    glColor3f(0.5, 0.5, 0.5);
    glLineWidth(2.0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(5.5, 5.5);
        glVertex2f(25.5, 5.5);
        glVertex2f(25.5, 25.5);
        glVertex2f(5.5, 25.5);
    glEnd();

    // 2. Gambar UI Tabel (Area Kanan)
    drawUI();

    glFlush();
}

// Fungsi Timer untuk Animasi
void timer(int value) {
    if (pointsToDraw <= allPoints.size()) {
        pointsToDraw++;
        glutPostRedisplay();
        glutTimerFunc(DELAY_ANIMASI, timer, 0);
    }
}

// Inisialisasi Program
void init() {
    glClearColor(0.0, 0.0, 0.0, 0.0); // Background Hitam
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // Atur sistem koordinat: Lebar ditambah UI_WIDTH untuk area teks
    gluOrtho2D(0.0, GRID_SIZE + UI_WIDTH, 0.0, GRID_SIZE);

    // Panggil fungsi DDA untuk menghitung 4 sisi persegi
    DDALine(5, 5, 25, 5, "Bawah");
    DDALine(25, 5, 25, 25, "Kanan");
    DDALine(25, 25, 5, 25, "Atas");
    DDALine(5, 25, 5, 5, "Kiri");
}

// Fungsi Utama
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    // Ukuran window diperlebar agar muat tabelnya (800x500 px)
    glutInitWindowSize(800, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Visualisasi DDA dengan Tabel Data");

    init();
    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0); // Jalankan timer
    glutMainLoop();
    return 0;
}