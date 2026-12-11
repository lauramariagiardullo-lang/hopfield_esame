
#include "matrice_pesi.hpp"
#include "costanti.hpp"
#include "doctest.h"
#include <fstream>
#include <sstream>

TEST_CASE("Testo Matrice_Pesi - costruttore -inizalizzazione a 0.0")
{
  pf::Matrice_Pesi hebbs;
  for (std::size_t i{0}; i != pf::N_neuroni; ++i) {
    for (std::size_t j{0}; j != pf::N_neuroni; ++j) {
      CHECK(hebbs(i, j) == 0.0);
    }
  }
}

TEST_CASE("Testo Matrice_Pesi - calcolo_elemento_ij - vettore pattern vuoto")
{
  std::vector<pf::Pattern> vp{};
  REQUIRE(vp.empty());
  std::size_t i{2};
  std::size_t j{21};
  pf::Matrice_Pesi hebbs;
  CHECK_THROWS(hebbs.calcolo_elemento_ij(vp, i, j));
}

TEST_CASE("Testo Matrice_Pesi - calcolo_matrice - vettore pattern vuoto")
{
  std::vector<pf::Pattern> vp{};
  REQUIRE(vp.empty());
  pf::Matrice_Pesi hebbs;
  CHECK_THROWS(hebbs.calcolo_matrice(vp));
}

TEST_CASE("Testo Matrice_Pesi - calcolo_matrice - uso di un singolo pattern")
{
  pf::Pattern p;
  p[1]  = pf::Stato_Neurone::negativo;
  p[2]  = pf::Stato_Neurone::negativo;
  p[3]  = pf::Stato_Neurone::negativo;
  p[4]  = pf::Stato_Neurone::negativo;
  p[5]  = pf::Stato_Neurone::negativo;
  p[16] = pf::Stato_Neurone::negativo;
  p[25] = pf::Stato_Neurone::negativo;
  p[26] = pf::Stato_Neurone::negativo;
  std::vector<pf::Pattern> vp{p};
  pf::Matrice_Pesi hebbs;
  hebbs.calcolo_matrice(vp);
  CHECK(hebbs(0, 0) == 0.0);
  CHECK(hebbs(0, 1) == doctest::Approx(-1.0 / pf::N_neuroni).epsilon(1e-5));
  CHECK(hebbs(1, 0) == doctest::Approx(-1.0 / pf::N_neuroni).epsilon(1e-5));
  CHECK(hebbs(30, 29) == doctest::Approx(1.0 / pf::N_neuroni).epsilon(1e-5));
  CHECK(hebbs(13, 6) == doctest::Approx(1.0 / pf::N_neuroni).epsilon(1e-5));
  CHECK(hebbs(6, 13) == doctest::Approx(1.0 / pf::N_neuroni).epsilon(1e-5));
  CHECK(hebbs(5, 16) == doctest::Approx(1.0 / pf::N_neuroni).epsilon(1e-5));
  CHECK(hebbs(16, 27) == doctest::Approx(-1.0 / pf::N_neuroni).epsilon(1e-5));
}

TEST_CASE("Testo Matrice_Pesi - calcolo_matrice - 3 pattern")
{
  pf::Pattern p1;
  p1[2]  = pf::Stato_Neurone::negativo;
  p1[3]  = pf::Stato_Neurone::negativo;
  p1[5]  = pf::Stato_Neurone::negativo;
  p1[19] = pf::Stato_Neurone::negativo;
  p1[24] = pf::Stato_Neurone::negativo;
  pf::Pattern p2;
  p2[6]  = pf::Stato_Neurone::negativo;
  p2[13] = pf::Stato_Neurone::negativo;
  p2[3]  = pf::Stato_Neurone::negativo;
  p2[29] = pf::Stato_Neurone::negativo;
  p2[11] = pf::Stato_Neurone::negativo;
  pf::Pattern p3;
  p3[24] = pf::Stato_Neurone::negativo;
  p3[17] = pf::Stato_Neurone::negativo;
  p3[14] = pf::Stato_Neurone::negativo;
  p3[19] = pf::Stato_Neurone::negativo;
  p3[8]  = pf::Stato_Neurone::negativo;

  std::vector<pf::Pattern> vp{p1, p2, p3};
  pf::Matrice_Pesi hebbs;
  hebbs.calcolo_matrice(vp);
  CHECK(hebbs(3, 3) == 0.0);
  CHECK(hebbs(24, 19) == doctest::Approx(3.0 / pf::N_neuroni).epsilon(1e-5));
  CHECK(hebbs(2, 3) == doctest::Approx(1.0 / pf::N_neuroni).epsilon(1e-5));
  CHECK(hebbs(2, 19) == doctest::Approx(1.0 / pf::N_neuroni).epsilon(1e-5));
  CHECK(hebbs(14, 8) == doctest::Approx(3.0 / pf::N_neuroni).epsilon(1e-5));
}

TEST_CASE("Testo Matrice_Pesi - calcolo_matrice - verifico diagonale nulla")
{
  pf::Pattern p1;
  p1[2]  = pf::Stato_Neurone::negativo;
  p1[3]  = pf::Stato_Neurone::negativo;
  p1[4]  = pf::Stato_Neurone::negativo;
  p1[19] = pf::Stato_Neurone::negativo;
  p1[24] = pf::Stato_Neurone::negativo;
  pf::Pattern p2;
  p2[6]  = pf::Stato_Neurone::negativo;
  p2[13] = pf::Stato_Neurone::negativo;
  p2[17] = pf::Stato_Neurone::negativo;
  p2[1]  = pf::Stato_Neurone::negativo;
  p2[11] = pf::Stato_Neurone::negativo;
  pf::Pattern p3;
  p3[24] = pf::Stato_Neurone::negativo;
  p3[7]  = pf::Stato_Neurone::negativo;
  p3[14] = pf::Stato_Neurone::negativo;
  p3[19] = pf::Stato_Neurone::negativo;
  p3[26] = pf::Stato_Neurone::negativo;

  pf::Matrice_Pesi hebbs;
  std::vector<pf::Pattern> vp{p1, p2, p3};
  hebbs.calcolo_matrice(vp);
  for (std::size_t i{0}; i != pf::N_neuroni; ++i) {
    CHECK(hebbs(i, i) == 0);
  }
}

TEST_CASE("Testo Matrice_Pesi - verifico simmetria")
{
  pf::Pattern p1;
  p1[2]  = pf::Stato_Neurone::negativo;
  p1[3]  = pf::Stato_Neurone::negativo;
  p1[4]  = pf::Stato_Neurone::negativo;
  p1[19] = pf::Stato_Neurone::negativo;
  p1[24] = pf::Stato_Neurone::negativo;
  pf::Pattern p2;
  p2[6]  = pf::Stato_Neurone::negativo;
  p2[13] = pf::Stato_Neurone::negativo;
  p2[17] = pf::Stato_Neurone::negativo;
  p2[1]  = pf::Stato_Neurone::negativo;
  p2[11] = pf::Stato_Neurone::negativo;
  pf::Pattern p3;
  p3[24] = pf::Stato_Neurone::negativo;
  p3[7]  = pf::Stato_Neurone::negativo;
  p3[14] = pf::Stato_Neurone::negativo;
  p3[19] = pf::Stato_Neurone::negativo;
  p3[26] = pf::Stato_Neurone::negativo;

  pf::Matrice_Pesi hebbs;
  std::vector<pf::Pattern> vp{p1, p2, p3};
  hebbs.calcolo_matrice(vp);
  {
    for (std::size_t i{0}; i != pf::N_neuroni; ++i) {
      for (std::size_t j{0}; j != pf::N_neuroni; ++j) {
        CHECK(hebbs(i, j) == hebbs(j, i));
      }
    }
  }
}

TEST_CASE("Testo () - modifica e lettura elementi non const")
{
  pf::Matrice_Pesi matrix(6);
  matrix(0, 4) = 4.2;
  matrix(4, 0) = 4.2;
  matrix(3, 5) = -1.8;
  matrix(5, 3) = -1.8;
  CHECK(matrix(0, 0) == 0.0);
  CHECK(matrix(0, 4) == 4.2);
  CHECK(matrix(4, 0) == 4.2);
  CHECK(matrix(3, 5) == -1.8);
  CHECK(matrix(5, 3) == -1.8);
  CHECK(matrix(1, 0) == 0.0);
  CHECK(matrix(4, 4) == 0.0);
}

TEST_CASE("testo () - lettura elementi const")
{
  pf::Matrice_Pesi matrix(6);
  matrix(0, 2) = 11.2;
  matrix(2, 0) = 11.2;
  matrix(4, 5) = -2.6;
  matrix(5, 4) = -2.6;
  pf::Matrice_Pesi const& matrix_const{matrix};
  CHECK(matrix_const(0, 2) == 11.2);
  CHECK(matrix_const(2, 0) == 11.2);
  CHECK(matrix_const(4, 5) == -2.6);
  CHECK(matrix_const(5, 4) == -2.6);
  CHECK(matrix_const(4, 4) == 0.0);
  CHECK(matrix_const(2, 3) == 0.0);
}

TEST_CASE("testo == - matrici vuote")
{
  pf::Matrice_Pesi m1(0);
  pf::Matrice_Pesi m2(0);
  CHECK(m1 == m2);
}

TEST_CASE(" testo == - matrice uguale a se stessa")
{
  pf::Matrice_Pesi matrix(6);
  CHECK(matrix == matrix);
}

TEST_CASE("testo == - matrici di dimensioni diverse")
{
  pf::Matrice_Pesi m1(5);
  pf::Matrice_Pesi m2(12);
  CHECK((m1 == m2) == false);
}

TEST_CASE("testo == - matrici con dimensioni uguali ma valori differenti")
{
  pf::Matrice_Pesi m1(5);
  m1(3, 4) = 2.8;
  m1(4, 3) = 2.8;
  m1(4, 1) = -7.1;
  m1(1, 4) = -7.1;
  pf::Matrice_Pesi m2(5);
  m2(1, 2) = 5.5;
  m2(2, 1) = 5.5;
  m2(3, 1) = -1.0;
  m2(1, 3) = -1.0;
  CHECK((m1 == m2) == false);
}

TEST_CASE("Testo salva - sovrascrittura di un file già esistente")
{
  std::filesystem::path path_file{"file_matrice"};
  std::ofstream file_txt_scrittura(path_file);
  file_txt_scrittura << "contenuto vecchio";
  pf::Matrice_Pesi matrix(4);
  matrix(0, 2) = -2.3;
  matrix(2, 0) = -2.3;
  CHECK_NOTHROW(matrix.salva(path_file));
  CHECK(std::filesystem::file_size(path_file) > 0);
  std::ifstream file_txt_lettura(path_file);
  std::string riga_0_attesa{"0 0 -2.2999999999999998 0 "};
  std::string riga_0_letta;
  std::getline(file_txt_lettura, riga_0_letta);
  CHECK(riga_0_letta == riga_0_attesa);
  std::filesystem::remove(path_file);
}

TEST_CASE("Testo salva - salvataggio su file contenuto in una cartella "
          "inesistente")
{
  std::filesystem::path p1{"cartella inesistente"};
  std::filesystem::path p2{p1 / "file_test"};
  REQUIRE(std::filesystem::exists(p1) == false);
  pf::Matrice_Pesi hebbs;
  CHECK_THROWS(hebbs.salva(p2));
}

TEST_CASE("Testo carica - caricamento da file inesistente")
{
  std::filesystem::path p{"file_inesistente"};
  pf::Matrice_Pesi hebbs;
  REQUIRE(std::filesystem::exists(p) == false);
  CHECK_THROWS(hebbs.carica(p));
}

TEST_CASE("Testo carica - caricamento da formato dati incompatibile")
{
  pf::Matrice_Pesi hebbs;
  std::filesystem::path p{"file_test"};
  std::ofstream file{p};
  REQUIRE(file);
  file << 1. << " " << 2. << " " << 7. << " " << "ciao \n";
  file.close();
  CHECK_THROWS(hebbs.carica(p));
  std::filesystem::remove(p);
}

TEST_CASE(
    "Testo salva e carica - salvattaggio e caricamento dello stesso oggetto")
{
  std::filesystem::path p{"test_file"};
  pf::Matrice_Pesi iniziale;
  iniziale(1, 5) = 3.5;
  iniziale(3, 8) = 2.;
  iniziale(9, 7) = -2.1;
  pf::Matrice_Pesi finale;
  iniziale.salva(p);
  finale.carica(p);
  CHECK(iniziale == finale);
  std::filesystem::remove(p);
}

TEST_CASE("Testo operator << - matrice con 3x3 con elementi positivi")
{
  pf::Matrice_Pesi matrix(3);
  matrix(0, 1) = 3.0;
  matrix(1, 0) = 3.0;
  std::ostringstream output;
  output << matrix;
  std::string stringa_matrix{"0 3 0 \n"
                             "3 0 0 \n"
                             "0 0 0 \n"};
  CHECK(output.str() == stringa_matrix);
}

TEST_CASE("testo operator << - matrice 3x3 con elementi misti")
{
  pf::Matrice_Pesi matrix(3);
  matrix(0, 2) = -5.0;
  matrix(2, 0) = -5.0;
  matrix(1, 2) = 2.0;
  matrix(2, 1) = 2.0;
  std::ostringstream output;
  output << matrix;
  std::string stringa_matrix{"0 0 -5 \n"
                             "0 0 2 \n"
                             "-5 2 0 \n"};
  CHECK(output.str() == stringa_matrix);
}

TEST_CASE("Testo operator << - matrice vuota")
{
  pf::Matrice_Pesi matrix(0);
  std::ostringstream output;
  output << matrix;
  std::string stringa_matrix("");
  CHECK(output.str() == stringa_matrix);
}

TEST_CASE("testo operator << - matrice con un solo elemento")
{
  pf::Matrice_Pesi matrix(1);
  std::ostringstream output;
  output << matrix;
  std::string stringa_matrix{"0 \n"};
  CHECK(output.str() == stringa_matrix);
}

TEST_CASE("testo operator << - verifico l'output della funzione")
{
  pf::Matrice_Pesi matrix(2);
  std::ostringstream output;
  CHECK(&(output << matrix) == &output);
}

TEST_CASE("testo operator >> - matrice 3x3 con elementi misti")
{
  pf::Matrice_Pesi matrix(3);
  std::istringstream input{"0 1 -4.1 1 0 0 -4.1 0 0"};
  input >> matrix;
  CHECK(matrix(0, 0) == 0.0);
  CHECK(matrix(0, 1) == 1.0);
  CHECK(matrix(0, 2) == doctest::Approx(-4.1).epsilon(0.0001));
  CHECK(matrix(1, 0) == 1.0);
  CHECK(matrix(1, 1) == 0.0);
  CHECK(matrix(1, 2) == 0.0);
  CHECK(matrix(2, 0) == doctest::Approx(-4.1).epsilon(0.0001));
  CHECK(matrix(2, 1) == 0.0);
  CHECK(matrix(2, 2) == 0.0);
}

TEST_CASE("testo operator >> - matrice con un solo elemento")
{
  pf::Matrice_Pesi matrix(1);
  std::istringstream input{"0"};
  input >> matrix;
  CHECK(matrix(0, 0) == 0.0);
}

TEST_CASE("testo operator >> - matrice vuota")
{
  std::istringstream input{""};
  pf::Matrice_Pesi matrix(0);
  CHECK_NOTHROW(input >> matrix);
}

TEST_CASE("testo operator >> - verifico l'output della funzione")
{
  pf::Matrice_Pesi matrix(2);
  std::istringstream input{"0 1 1 0"};
  CHECK(&(input >> matrix) == &input);
}
