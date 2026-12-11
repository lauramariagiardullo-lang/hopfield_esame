#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "immagine.hpp"
#include "doctest.h"
#include <fstream>

TEST_CASE("testo get_file_names - cartella vuota")
{
  std::filesystem::path p{"cartella"};
  REQUIRE(std::filesystem::create_directory(p));
  REQUIRE(std::filesystem::is_empty(p));
  CHECK_THROWS(pf::get_file_names(p));
  std::filesystem::remove_all(p);
}

TEST_CASE("testo get_file_names - nessun regular file disponibile")
{
  std::filesystem::path p1{"cart_1"};
  std::filesystem::path p2{p1 / "cart_2"};
  std::filesystem::path p3{p1 / "cart 3"};
  REQUIRE(std::filesystem::create_directories(p2));
  REQUIRE(std::filesystem::create_directories(p3));
  CHECK_THROWS(pf::get_file_names(p1));
  std::filesystem::remove_all(p1);
}

TEST_CASE("testo get_file_names - path fornito non corrisponde a una cartella "
          "- path è un file")
{
  std::filesystem::path p{"file"};
  std::ofstream file{"file"};
  REQUIRE(file);
  CHECK_THROWS(pf::get_file_names(p));
  std::filesystem::remove(p);
}

TEST_CASE("testo get_file_names - path inesistente")
{
  std::filesystem::path p{"path"};
  CHECK_THROWS(pf::get_file_names(p));
}

TEST_CASE("testo get_file_names - tre file con stessa estensione")
{
  std::filesystem::path p{"cartella"};
  REQUIRE(std::filesystem::create_directory(p));
  std::ofstream file1(p / "img_a.png");
  std::ofstream file2(p / "img_b.png");
  std::ofstream file3(p / "img_c.png");
  REQUIRE(file1);
  REQUIRE(file2);
  REQUIRE(file3);
  std::vector<std::filesystem::path> risultato{pf::get_file_names(p)};
  CHECK(risultato
        == std::vector<std::filesystem::path>{p / "img_a.png", p / "img_b.png",
                                              p / "img_c.png"});
  std::filesystem::remove_all(p);
}

TEST_CASE("testo get_file_names - quattro file con estensioni diverse")
{
  std::filesystem::path p{"cartella"};
  REQUIRE(std::filesystem::create_directory(p));
  std::ofstream file1{p / "file_a.txt"};
  std::ofstream file2{p / "file_b.png"};
  std::ofstream file3{p / "file_c.jpg"};
  std::ofstream file4{p / "file_d.mp3"};
  REQUIRE(file1);
  REQUIRE(file2);
  REQUIRE(file3);
  REQUIRE(file4);
  std::vector<std::filesystem::path> risultato{pf::get_file_names(p)};
  CHECK(risultato
        == std::vector<std::filesystem::path>{
            p / "file_a.txt", p / "file_b.png", p / "file_c.jpg",
            p / "file_d.mp3"});
  std::filesystem::remove_all(p);
}

TEST_CASE("testo costruttore - file vuoto")
{
  std::filesystem::path p{"file"};
  std::ofstream file_vuoto(p);
  REQUIRE(file_vuoto);
  CHECK_THROWS(pf::Immagine(p));
  std::filesystem::remove(p);
}

TEST_CASE("testo costruttore - file non contenente un'immagine")
{
  std::filesystem::path p{"file"};
  std::ofstream file_non_valido(p);
  REQUIRE(file_non_valido);
  file_non_valido << "file non valido \n";
  CHECK_THROWS(pf::Immagine(p));
  std::filesystem::remove(p);
}

TEST_CASE("testo costruttore - file valido")
{
  CHECK_NOTHROW(pf::Immagine("/home/mariavittoria/hopfield_esame/"
                             "immagini_addestramento_rete/coca_cola.png"));
}

TEST_CASE("testo size_originale - confronto con le dimensioni attese (3 casi)")
{
  pf::Immagine img1("/home/mariavittoria/hopfield_esame/"
                    "immagini_addestramento_rete/coca_cola.png");
  cv::Size dimensioni_attese_1{697, 972};
  pf::Immagine img2("/home/mariavittoria/hopfield_esame/"
                    "immagini_addestramento_rete/foto_zebra.jpg");
  cv::Size dimensioni_attese_2{600, 900};
  pf::Immagine img3("/home/mariavittoria/hopfield_esame/"
                    "immagini_addestramento_rete/orca.png");
  cv::Size dimensioni_attese_3{782, 827};
  CHECK(img1.size_originale() == dimensioni_attese_1);
  CHECK(img2.size_originale() == dimensioni_attese_2);
  CHECK(img3.size_originale() == dimensioni_attese_3);
}

TEST_CASE(
    "testo conversione_openCV_to_SFML - verifico il numero di canali finali")
{
  cv::Mat originale(400, 300, CV_8UC3, cv::Scalar(33, 20, 55));
  cv::Mat binarizzata(30, 30, CV_8UC1, cv::Scalar(250));
  REQUIRE(cv::imwrite(
      "/home/mariavittoria/hopfield_esame/file_immagini_test/originale.png",
      originale));
  REQUIRE(cv::imwrite(
      "/home/mariavittoria/hopfield_esame/file_immagini_test/binarizzata.png",
      binarizzata));
  pf::Immagine img_1(
      "/home/mariavittoria/hopfield_esame/file_immagini_test/originale.png");
  pf::Immagine img_2(
      "/home/mariavittoria/hopfield_esame/file_immagini_test/binarizzata.png");
  pf::image_4campi quattro_ch_1{img_1.conversione_openCV_to_SFML()};
  pf::image_4campi quattro_ch_2{img_2.conversione_openCV_to_SFML()};
  CHECK(quattro_ch_1.image_originale_4campi.channels() == 4);
  CHECK(quattro_ch_2.image_binarizzata_4campi.channels() == 4);
  std::filesystem::remove(
      "/home/mariavittoria/hopfield_esame/file_immagini_test/originale.png");
  std::filesystem::remove(
      "/home/mariavittoria/hopfield_esame/file_immagini_test/binarizzata.png");
}