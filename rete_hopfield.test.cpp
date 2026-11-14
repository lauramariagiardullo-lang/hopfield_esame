#include "rete_hopfield.hpp"
#include "doctest.h"
#include <fstream>

TEST_CASE("testo apprendimento - cartella vuota")
{
  std::filesystem::path path_cartella{"cartella_immagini"};
  std::filesystem::path path_file{"file_txt"};
  REQUIRE(std::filesystem::create_directory(path_cartella));
  pf::Rete_Hopfield rete;
  CHECK_THROWS(rete.apprendimento(path_cartella, path_file));
  std::filesystem::remove(path_cartella);
  std::filesystem::remove(path_file);
}

TEST_CASE("testo apprendimento - cartella contenente file non valido")
{
  std::filesystem::path path_cartella{"cartella_immagini"};
  REQUIRE(std::filesystem::create_directory(path_cartella));
  std::ofstream file_non_valido(path_cartella / "file_non_valido");
  file_non_valido << "file di testo";
  pf::Rete_Hopfield rete;
  std::filesystem::path path_file{"file"};
  CHECK_THROWS(rete.apprendimento(path_cartella, path_file));
  std::filesystem::remove_all(path_cartella);
  std::filesystem::remove(path_file);
}

TEST_CASE("testo apprendimento - cartella inesistente")
{
  std::filesystem::path path_cartella{"cartella"};
  std::filesystem::path path_file{"file"};
  pf::Rete_Hopfield rete;
  CHECK_THROWS(rete.apprendimento(path_cartella, path_file));
  std::filesystem::remove(path_cartella);
  std::filesystem::remove(path_file);
}

TEST_CASE("testo apprendimento - 11 immagini valide")
{
  std::filesystem::path path_file{"file_txt"};
  pf::Rete_Hopfield rete;
  CHECK_NOTHROW(rete.apprendimento(
      "/home/mariavittoria/hopfield_esame/immagini_addestramento_rete",
      path_file));
  CHECK(std::filesystem::is_regular_file(path_file));
  CHECK(std::filesystem::file_size(path_file) > 0);
  std::filesystem::remove(path_file);
}

TEST_CASE("testo aggiornamento_singolo_neurone - somma positiva")
{
  std::filesystem::path p{"file"};
  pf::Pattern corrotto(6, pf::Stato_Neurone::positivo);
  corrotto[2] = pf::Stato_Neurone::negativo;
  corrotto[0] = pf::Stato_Neurone::negativo;
  pf::Matrice_Pesi matrix(6);
  matrix(1, 4) = 8.7;
  matrix(4, 1) = 8.7;
  matrix(1, 3) = 6.2;
  matrix(3, 1) = 6.2;
  matrix(1, 2) = 2.1;
  matrix(2, 1) = 2.1;
  matrix(1, 0) = -1.0;
  matrix(0, 1) = -1.0;
  matrix.salva(p);
  pf::Rete_Hopfield rete(6, p);
  rete.aggiornamento_singolo_neurone(corrotto, 1);
  CHECK(corrotto[1] == pf::Stato_Neurone::positivo);
  CHECK(corrotto[0] == pf::Stato_Neurone::negativo); // verifico che gli altri
                                                     // elementi siano invariati
  CHECK(corrotto[2] == pf::Stato_Neurone::negativo);
  CHECK(corrotto[3] == pf::Stato_Neurone::positivo);
  CHECK(corrotto[4] == pf::Stato_Neurone::positivo);
  std::filesystem::remove(p);
}

TEST_CASE("testo aggiornamento_singolo_neurone - somma negativa")
{
  std::filesystem::path p{"file"};
  pf::Pattern corrotto(5, pf::Stato_Neurone::negativo);
  corrotto[1] = pf::Stato_Neurone::positivo;
  corrotto[3] = pf::Stato_Neurone::positivo;
  pf::Matrice_Pesi matrix(5);
  matrix(2, 1) = -3.6;
  matrix(1, 2) = -3.6;
  matrix(2, 4) = 4.8;
  matrix(4, 2) = 4.8;
  matrix(2, 0) = 1.1;
  matrix(0, 2) = 1.1;
  matrix.salva(p);
  pf::Rete_Hopfield rete(5, p);
  rete.aggiornamento_singolo_neurone(corrotto, 2);
  CHECK(corrotto[2] == pf::Stato_Neurone::negativo);
  CHECK(corrotto[0] == pf::Stato_Neurone::negativo);
  CHECK(corrotto[1] == pf::Stato_Neurone::positivo);
  CHECK(corrotto[3] == pf::Stato_Neurone::positivo);
  CHECK(corrotto[4] == pf::Stato_Neurone::negativo);
  std::filesystem::remove(p);
}

TEST_CASE("testo aggiornamento_singolo_neurone - somma nulla")
{
  std::filesystem::path p{"file"};
  pf::Pattern corrotto1(5, pf::Stato_Neurone::positivo);
  pf::Pattern corrotto2(5, pf::Stato_Neurone::negativo);
  pf::Matrice_Pesi matrix(5);
  matrix(1, 0) = 1.0;
  matrix(0, 1) = 1.0;
  matrix(1, 2) = -1.0;
  matrix(2, 1) = -1.0;
  matrix.salva(p);
  pf::Rete_Hopfield rete(5, p);
  rete.aggiornamento_singolo_neurone(corrotto1, 1);
  rete.aggiornamento_singolo_neurone(corrotto2, 1);
  CHECK(corrotto1[1] == pf::Stato_Neurone::positivo);
  CHECK(corrotto2[1] == pf::Stato_Neurone::negativo);
  std::filesystem::remove(p);
}

TEST_CASE("testo aggiornamento_pattern - pattern corrotto cambia parzialmente "
          "(cambiano 2 neuorni)")
{
  std::filesystem::path p{"file"};
  pf::Matrice_Pesi matrix(4);
  matrix(0, 1) = -0.5;
  matrix(0, 2) = -0.5;
  matrix(0, 3) = 0.5;
  matrix(1, 0) = -0.5;
  matrix(1, 2) = 0.5;
  matrix(1, 3) = -0.5;
  matrix(2, 0) = -0.5;
  matrix(2, 1) = 0.5;
  matrix(2, 3) = -0.5;
  matrix(3, 0) = 0.5;
  matrix(3, 1) = -0.5;
  matrix(3, 2) = -0.5;
  matrix.salva(p);
  pf::Rete_Hopfield rete(4, p);
  pf::Pattern atteso(4, pf::Stato_Neurone::positivo);
  atteso[0] = pf::Stato_Neurone::negativo;
  atteso[3] = pf::Stato_Neurone::negativo;
  pf::Pattern corrotto(4, pf::Stato_Neurone::positivo);
  corrotto[1] = pf::Stato_Neurone::negativo;
  corrotto[3] = pf::Stato_Neurone::negativo;
  CHECK(rete.aggiornamento_pattern(corrotto) == atteso);
  std::filesystem::remove(p);
}

TEST_CASE("testo funzione_energia - pattern con 3 neuroni misti")
{
  std::filesystem::path path{"file"};
  pf::Pattern p(3, pf::Stato_Neurone::positivo);
  p[1] = pf::Stato_Neurone::negativo;
  pf::Matrice_Pesi matrix(3);
  matrix(0, 1) = 1;
  matrix(0, 2) = -1;
  matrix(1, 0) = 1;
  matrix(1, 2) = 1;
  matrix(2, 0) = -1;
  matrix(2, 1) = 1;
  matrix.salva(path);
  pf::Rete_Hopfield rete(3, path);
  CHECK(rete.funzione_energia(p) == 3.0);
  std::filesystem::remove(path);
}

TEST_CASE("testo funzione_energia - pattern con 3 neuroni positivi")
{
  std::filesystem::path path{"file"};
  pf::Pattern p(3, pf::Stato_Neurone::positivo);
  pf::Matrice_Pesi matrix(3);
  matrix(0, 1) = 1;
  matrix(0, 2) = -1;
  matrix(1, 0) = 1;
  matrix(1, 2) = 1;
  matrix(2, 0) = -1;
  matrix(2, 1) = 1;
  matrix.salva(path);
  pf::Rete_Hopfield rete(3, path);
  CHECK(rete.funzione_energia(p) == -1.0);
  std::filesystem::remove(path);
}

TEST_CASE("testo funzione_energia - pattern con 4 neuroni negativi")
{
  std::filesystem::path path{"file"};
  pf::Pattern p(4, pf::Stato_Neurone::negativo);
  pf::Matrice_Pesi matrix(4);
  matrix(0, 1) = 1;
  matrix(0, 2) = -1;
  matrix(0, 3) = 1;
  matrix(1, 0) = 1;
  matrix(1, 2) = 1;
  matrix(1, 3) = -1;
  matrix(2, 0) = -1;
  matrix(2, 1) = 1;
  matrix(2, 3) = 1;
  matrix(3, 0) = 1;
  matrix(3, 1) = -1;
  matrix(3, 2) = 1;
  matrix.salva(path);
  pf::Rete_Hopfield rete(4, path);
  CHECK(rete.funzione_energia(p) == -2.0);
  std::filesystem::remove(path);
}

TEST_CASE("testo funzione_energia - matrice dei pesi completamente nulla")
{
  std::filesystem::path path{"file"};
  pf::Pattern p(4, pf::Stato_Neurone::positivo);
  pf::Matrice_Pesi matrix(4);
  matrix.salva(path);
  pf::Rete_Hopfield rete(4, path);
  CHECK(rete.funzione_energia(p) == 0.0);
  std::filesystem::remove(path);
}

TEST_CASE("testo funzione_energia - pattern e matrice dei pesi vuoti")
{
  std::filesystem::path path{"file"};
  pf::Pattern p(0, pf::Stato_Neurone::positivo);
  pf::Matrice_Pesi matrix(0);
  matrix.salva(path);
  pf::Rete_Hopfield rete(0, path);
  CHECK(rete.funzione_energia(p) == 0.0);
  std::filesystem::remove(path);
}
