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
  CHECK_NOTHROW(pf::Immagine(pf::directory_progetto
                             / "hopfield_esame/"
                               "immagini_addestramento_rete/coca_cola.png"));
}

TEST_CASE(
    "testo costruttore - immagine con dimensioni non valide, troppo piccole")
{
  cv::Mat originale(20, 20, CV_8UC3, cv::Scalar(30, 120, 180));
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  CHECK_THROWS(
      pf::Immagine(pf::directory_progetto
                   / "hopfield_esame/file_immagini_test/originale.png"));
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}

TEST_CASE("testo costruttore - immagine con altezza non valida e rapporto "
          "lati troppo grande")
{
  cv::Mat originale(10, 120, CV_8UC3, cv::Scalar(20, 50, 200));
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  CHECK_THROWS(
      pf::Immagine(pf::directory_progetto
                   / "hopfield_esame/file_immagini_test/originale.png"));
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}

TEST_CASE("testo costruttore - immagine con larghezza non valida e rapporto "
          "lati valido")
{
  cv::Mat originale(100, 20, CV_8UC3, cv::Scalar(20, 50, 200));
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  CHECK_THROWS(
      pf::Immagine(pf::directory_progetto
                   / "hopfield_esame/file_immagini_test/originale.png"));
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}

TEST_CASE(
    "testo costruttore - dimensioni valide ma rapporto lati troppo grande")
{
  cv::Mat originale(30, 270, CV_8UC3, cv::Scalar(20, 50, 200));
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  CHECK_THROWS(
      pf::Immagine(pf::directory_progetto
                   / "hopfield_esame/file_immagini_test/originale.png"));
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}

TEST_CASE("testo costruttore - immagine valida con rapporto dimensioni lati "
          "pari al valore limite")
{
  cv::Mat originale(40, 280, CV_8UC3, cv::Scalar(20, 50, 200));
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  CHECK_NOTHROW(
      pf::Immagine(pf::directory_progetto
                   / "hopfield_esame/file_immagini_test/originale.png"));
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}

TEST_CASE("testo size_originale - confronto con le dimensioni attese (3 casi)")
{
  pf::Immagine img1(pf::directory_progetto
                    / "hopfield_esame/"
                      "immagini_addestramento_rete/coca_cola.png");
  cv::Size dimensioni_attese_1{697, 972};
  pf::Immagine img2(pf::directory_progetto
                    / "hopfield_esame/"
                      "immagini_addestramento_rete/foto_zebra.jpg");
  cv::Size dimensioni_attese_2{600, 900};
  pf::Immagine img3(pf::directory_progetto
                    / "hopfield_esame/"
                      "immagini_addestramento_rete/orca.png");
  cv::Size dimensioni_attese_3{782, 827};
  CHECK(img1.size_originale() == dimensioni_attese_1);
  CHECK(img2.size_originale() == dimensioni_attese_2);
  CHECK(img3.size_originale() == dimensioni_attese_3);
}

TEST_CASE("testo verifica_dimensioni_originale - dimensioni valide")
{
  cv::Mat originale(100, 120, CV_8UC3, cv::Scalar(20, 50, 200));
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  pf::Immagine img(pf::directory_progetto
                   / "hopfield_esame/file_immagini_test/originale.png");
  CHECK(img.verifica_dimensioni_originale());
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}

TEST_CASE("testo verifica_dimensioni_originale - dimensioni valide pari al "
          "valore limite(30)")
{
  cv::Mat originale(30, 30, CV_8UC3, cv::Scalar(20, 50, 200));
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  pf::Immagine img(pf::directory_progetto
                   / "hopfield_esame/file_immagini_test/originale.png");
  CHECK(img.verifica_dimensioni_originale());
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}

TEST_CASE(
    "testo resize_interpolazione - verifico le corrette dimensioni finali")
{
  pf::Immagine img(pf::directory_progetto
                   / "hopfield_esame/"
                     "immagini_addestramento_rete/coca_cola.png");
  cv::Mat interpolata{img.resize_interpolazione()};
  cv::Size dim_attese{30, 30};
  CHECK(interpolata.size() == dim_attese);
}

TEST_CASE("testo resize_interpolazione - verifico che l'immagine finale sia a "
          "3 canali")
{
  pf::Immagine img(pf::directory_progetto
                   / "hopfield_esame/"
                     "immagini_addestramento_rete/coca_cola.png");
  cv::Mat interpolata{img.resize_interpolazione()};
  CHECK(interpolata.type() == CV_8UC3);
}

TEST_CASE("testo resize_interpolazione - verifico i colori finali, immagine di "
          "partenza monocromatica")
{
  cv::Mat originale(300, 400, CV_8UC3, cv::Scalar(200, 40, 60));
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  pf::Immagine img(pf::directory_progetto
                   / "hopfield_esame/file_immagini_test/originale.png");
  cv::Mat interpolata{img.resize_interpolazione()};
  for (int i{0}; i != interpolata.rows; ++i) {
    for (int j{0}; j != interpolata.cols; ++j) {
      CHECK((interpolata.at<cv::Vec3b>(i, j)) == cv::Vec3b(200, 40, 60));
    }
  }
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}

TEST_CASE("testo binarizzazione - immagine di partenza nera")
{
  cv::Mat originale(400, 300, CV_8UC3, cv::Scalar(0, 0, 0));
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  pf::Immagine img(pf::directory_progetto
                   / "hopfield_esame/file_immagini_test/originale.png");
  cv::Mat img_interpolata{img.resize_interpolazione()};
  pf::Pattern p{img.binarizzazione()};
  pf::Pattern atteso(900, pf::Stato_Neurone::negativo);
  CHECK(p == atteso);
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}

TEST_CASE("testo binarizzazione - immagine di partenza bianca")
{
  cv::Mat originale(400, 300, CV_8UC3, cv::Scalar(255, 255, 255));
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  pf::Immagine img(pf::directory_progetto
                   / "hopfield_esame/file_immagini_test/originale.png");
  cv::Mat img_interpolata{img.resize_interpolazione()};
  pf::Pattern p{img.binarizzazione()};
  pf::Pattern atteso(900, pf::Stato_Neurone::positivo);
  CHECK(p == atteso);
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}

TEST_CASE(
    "testo binarizzazione - immagine di partenza sul valore di soglia") // dovrebbe
                                                                        // dare
                                                                        // negativo
                                                                        // per
                                                                        // come
                                                                        // è
                                                                        // definita
                                                                        // threshold
                                                                        // in
                                                                        // openCV
{
  cv::Mat originale(400, 300, CV_8UC3, cv::Scalar(127, 127, 127));
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  pf::Immagine img(pf::directory_progetto
                   / "hopfield_esame/file_immagini_test/originale.png");
  cv::Mat img_interpolata{img.resize_interpolazione()};
  pf::Pattern p{img.binarizzazione()};
  pf::Pattern atteso(900, pf::Stato_Neurone::negativo);
  CHECK(p == atteso);
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}

TEST_CASE("testo binarizzazione - verifico pattern finale completamente "
          "negativo (con immagine di "
          "partenza monocromatica non tutta nera)")
{
  cv::Mat originale(400, 300, CV_8UC3, cv::Scalar(40, 60, 80));
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  pf::Immagine img(pf::directory_progetto
                   / "hopfield_esame/file_immagini_test/originale.png");
  cv::Mat interpolata{img.resize_interpolazione()};
  pf::Pattern p{img.binarizzazione()};
  pf::Pattern atteso(900, pf::Stato_Neurone::negativo);
  CHECK(p == atteso);
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}

TEST_CASE("testo binarizzazione - verifico pattern finale completamente "
          "positivo (con immagine di partenza monocromatica non tutta bianca)")
{
  cv::Mat originale(300, 400, CV_8UC3, cv::Scalar(150, 180, 90));
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  pf::Immagine img(pf::directory_progetto
                   / "hopfield_esame/file_immagini_test/originale.png");
  cv::Mat img_interpolata{img.resize_interpolazione()};
  pf::Pattern p{img.binarizzazione()};
  pf::Pattern atteso(900, pf::Stato_Neurone::positivo);
  CHECK(p == atteso);
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}

TEST_CASE("testo binarizzazione - verifico pattern finale misto")
{
  cv::Mat originale(30, 30, CV_8UC3, cv::Scalar(50, 60, 70));
  originale.at<cv::Vec3b>(0, 0)   = {0, 0, 0};
  originale.at<cv::Vec3b>(15, 15) = {255, 255, 255};
  originale.at<cv::Vec3b>(1, 4)   = {150, 180, 130};
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  pf::Immagine img(pf::directory_progetto
                   / "hopfield_esame/file_immagini_test/originale.png");
  cv::Mat img_interpolata{img.resize_interpolazione()};
  pf::Pattern p{img.binarizzazione()};
  CHECK(p[0] == pf::Stato_Neurone::negativo);
  CHECK(p[1] == pf::Stato_Neurone::negativo);
  CHECK(p[34] == pf::Stato_Neurone::positivo);
  CHECK(p[465] == pf::Stato_Neurone::positivo);
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}

TEST_CASE(
    "testo conversione_openCV_to_SFML - verifico il numero di canali finali")
{
  cv::Mat originale(400, 300, CV_8UC3, cv::Scalar(33, 20, 55));
  cv::Mat binarizzata(30, 30, CV_8UC1, cv::Scalar(250));
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  pf::Immagine img_1(pf::directory_progetto
                     / "hopfield_esame/file_immagini_test/originale.png");
  img_1.resize_interpolazione();
  img_1.binarizzazione();
  pf::image_4campi quattro_ch_1{img_1.conversione_openCV_to_SFML()};
  CHECK(quattro_ch_1.image_originale_4campi.channels() == 4);
  CHECK(quattro_ch_1.image_binarizzata_4campi.channels() == 4);
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}

TEST_CASE(
    "testo conversione_openCV_to_SFML - conversione pixel immagine originale")
{
  cv::Mat originale(600, 400, CV_8UC3, cv::Scalar(90, 50, 40));
  REQUIRE(cv::imwrite(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png",
                      originale));
  pf::Immagine img(pf::directory_progetto
                   / "hopfield_esame/file_immagini_test/originale.png");
  pf::image_4campi quattro_ch{img.conversione_openCV_to_SFML()};
  cv::Vec4b pixel_0{quattro_ch.image_originale_4campi.at<cv::Vec4b>(0, 0)};
  cv::Vec4b pixel_1{quattro_ch.image_originale_4campi.at<cv::Vec4b>(50, 50)};
  CHECK(pixel_0[0] == 40);
  CHECK(pixel_0[1] == 50);
  CHECK(pixel_0[2] == 90);
  CHECK(pixel_0[3] == 255);
  CHECK(pixel_1[0] == 40);
  CHECK(pixel_1[1] == 50);
  CHECK(pixel_1[2] == 90);
  CHECK(pixel_1[3] == 255);
  std::filesystem::remove(pf::directory_progetto
                          / "hopfield_esame/file_immagini_test/originale.png");
}
