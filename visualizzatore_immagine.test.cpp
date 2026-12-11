#include "visualizzatore_immagine.hpp"
#include "doctest.h"

TEST_CASE("testo visualizzatore_immagine - immagine valida")
{
  pf::Immagine img("/home/mariavittoria/hopfield_esame/"
                   "immagini_addestramento_rete/foto_zebra.jpg");
  CHECK_NOTHROW(pf::Visualizzatore_Immagine{img});
}

TEST_CASE("testo visualizzatore_immagine - gestione di più visualizzatori "
          "validi contemporaneamente")
{
  pf::Immagine img1("/home/mariavittoria/hopfield_esame/"
                    "immagini_addestramento_rete/foto_zebra.jpg");
  pf::Immagine img2("/home/mariavittoria/hopfield_esame/"
                    "immagini_addestramento_rete/einstein.png");
  pf::Immagine img3("/home/mariavittoria/hopfield_esame/"
                    "immagini_addestramento_rete/pinocchio.png");
  CHECK_NOTHROW(pf::Visualizzatore_Immagine view1{img1});
  CHECK_NOTHROW(pf::Visualizzatore_Immagine view2{img2});
  CHECK_NOTHROW(pf::Visualizzatore_Immagine view3{img3});
}

TEST_CASE("testo show_image - immagine valida e finestra con dimensioni "
          "maggiori dell'oggetto img")
{
  pf::Immagine img("/home/mariavittoria/hopfield_esame/"
                   "immagini_addestramento_rete/foto_zebra.jpg");
  pf::Visualizzatore_Immagine view(img);
  sf::RenderWindow window(sf::VideoMode(1450, 1100), "test");
  window.setVisible(false);
  REQUIRE(window.isOpen());
  CHECK_NOTHROW(view.show_image(window));
  window.close();
}

TEST_CASE("testo show_image - visualizzazione ripetuta della stessa immagine")
{
  pf::Immagine img("/home/mariavittoria/hopfield_esame/"
                   "immagini_addestramento_rete/foto_zebra.jpg");
  sf::RenderWindow w(sf::VideoMode(1450, 1100), "test");
  w.setVisible(false);
  REQUIRE(w.isOpen());
  pf::Visualizzatore_Immagine view(img);
  CHECK_NOTHROW(view.show_image(w));
  CHECK_NOTHROW(view.show_image(w));
  CHECK_NOTHROW(view.show_image(w));
  CHECK_NOTHROW(view.show_image(w));
  w.close();
}

TEST_CASE("testo show_image - immagine valida e finestra con dimensioni minori "
          "dell'oggetto img")
{
  pf::Immagine img("/home/mariavittoria/hopfield_esame/"
                   "immagini_addestramento_rete/foto_zebra.jpg");
  sf::RenderWindow w(sf::VideoMode(100, 100), "test");
  w.setVisible(false);
  REQUIRE(w.isOpen());
  pf::Visualizzatore_Immagine view(img);
  CHECK_NOTHROW(view.show_image(w));
  w.close();
}

TEST_CASE("testo gestione_finestra - immagine valida")
{
  pf::Immagine img("/home/mariavittoria/hopfield_esame/"
                   "immagini_addestramento_rete/foto_zebra.jpg");
  pf::Visualizzatore_Immagine view(img);
  sf::RenderWindow w(sf::VideoMode(1450, 1100), "test");
  w.setVisible(false);
  REQUIRE(w.isOpen());
  CHECK_NOTHROW(view.gestione_finestra(w, view));
}

TEST_CASE("testo gestione_finestra - finestra chiusa prima della chiamata")
{
  pf::Immagine img("/home/mariavittoria/hopfield_esame/"
                   "immagini_addestramento_rete/foto_zebra.jpg");
  pf::Visualizzatore_Immagine view{img};
  sf::RenderWindow w(sf::VideoMode(1450, 1100), "test");
  w.setVisible(false);
  w.close();
  CHECK_NOTHROW(view.gestione_finestra(w, view));
}

TEST_CASE("testo calcolo_posizione_binarizzata - scala = 1, verifico la "
          "centratura orizzontale")
{
  sf::Vector2f posizione_originale{100.f, 50.f};
  sf::Vector2u dimensioni_originale{400, 300};
  std::size_t larghezza_finestra{1000};
  CHECK((pf::calcolo_posizione_binarizzata(posizione_originale,
                                           dimensioni_originale,
                                           larghezza_finestra, 1.f))
            .x
        == 735.f);
}

TEST_CASE("testo calcolo_posizione_binarizzata - scala = 1, verifico la "
          "centratura verticale ")
{
  sf::Vector2f posizione_originale{100.f, 50.f};
  sf::Vector2u dimensioni_originale{400, 300};
  std::size_t larghezza_finestra{1000};
  CHECK((pf::calcolo_posizione_binarizzata(posizione_originale,
                                           dimensioni_originale,
                                           larghezza_finestra, 1.f))
            .y
        == 185.f);
}

TEST_CASE("testo calcolo_posizione_binarizzata - scala = 2")
{
  sf::Vector2f posizione_originale{100.f, 50.f};
  sf::Vector2u dimensioni_originale{400, 300};
  std::size_t larghezza_finestra{1000};
  CHECK((pf::calcolo_posizione_binarizzata(posizione_originale,
                                           dimensioni_originale,
                                           larghezza_finestra, 2.f))
            .x
        == 720.f);
  CHECK((pf::calcolo_posizione_binarizzata(posizione_originale,
                                           dimensioni_originale,
                                           larghezza_finestra, 2.f))
            .y
        == 170.f);
}

TEST_CASE("testo calcolo_posizione_binarizzata - scala = 0.5")
{
  sf::Vector2f posizione_originale{100.f, 50.f};
  sf::Vector2u dimensioni_originale{400, 300};
  std::size_t larghezza_finestra{1000};
  CHECK((pf::calcolo_posizione_binarizzata(posizione_originale,
                                           dimensioni_originale,
                                           larghezza_finestra, 0.5f))
            .x
        == 742.5f);
  CHECK((pf::calcolo_posizione_binarizzata(posizione_originale,
                                           dimensioni_originale,
                                           larghezza_finestra, 0.5f))
            .y
        == 192.5f);
}

TEST_CASE(
    "testo plot_grafico - serie di dati valida a valori positivi - 4 punti")
{
  std::vector<double> x{1.0, 2.0, 3.0, 4.0};
  std::vector<double> y{5.3, 3.2, 2.0, 1.1};
  pf::dati_grafico dg{"test", "iterazioni", "energia", y, x};
  plstream plot;
  plot.sdev("null");
  CHECK_NOTHROW(pf::plot_grafico(dg, plot));
}

TEST_CASE("testo plot_grafico - serie di dati valida a valori misti - 5 punti")
{
  std::vector<double> x{1.0, 2.0, 3.0, 4.0, 5.0};
  std::vector<double> y{4.5, 3.1, 2.0, -1.4, -2.8};
  pf::dati_grafico dg{"test", "iterazioni", "energia", y, x};
  plstream plot;
  plot.sdev("null");
  CHECK_NOTHROW(pf::plot_grafico(dg, plot));
}

TEST_CASE("testo plot_grafico - un solo punto")
{
  std::vector<double> x{1.0};
  std::vector<double> y{2.5};
  pf::dati_grafico dg{"test", "iterazioni", "energia", y, x};
  plstream plot;
  plot.sdev("null");
  CHECK_NOTHROW(pf::plot_grafico(dg, plot));
}

TEST_CASE("testo plot_grafico - dati non validi - vettori dati vuoti")
{
  std::vector<double> x(0);
  std::vector<double> y(0);
  REQUIRE(x.empty());
  REQUIRE(y.empty());
  pf::dati_grafico dg{"test", "iterazioni", "energia", y, x};
  plstream plot;
  plot.sdev("null");
  CHECK_THROWS(pf::plot_grafico(dg, plot));
}

TEST_CASE(
    "testo plot_grafico - dati non validi - dimensioni vettori differenti")
{
  std::vector<double> x{1.0, 2.0};
  std::vector<double> y{3.4, 3.2, 1.1};
  pf::dati_grafico dg{"test", "iterazioni", "energia", y, x};
  plstream plot;
  plot.sdev("null");
  CHECK_THROWS(pf::plot_grafico(dg, plot));
}

TEST_CASE("testo calcolo_limiti - serie di 4 punti a valori positivi")
{
  std::vector<double> x{1.0, 2.0, 3.0, 4.0};
  std::vector<double> y{9.3, 5.6, 3.1, 2.5};
  pf::dati_grafico dg{"test", "iterazioni", "energia", y, x};
  pf::limiti_grafico lg{pf::calcolo_limiti(dg)};
  CHECK(lg.x_min == doctest::Approx(0.0).epsilon(1e-6));
  CHECK(lg.x_max == doctest::Approx(9.0).epsilon(1e-6));
  CHECK(lg.y_min == doctest::Approx(-2.5).epsilon(1e-6));
  CHECK(lg.y_max == doctest::Approx(14.3).epsilon(1e-6));
}

TEST_CASE("testo calcolo_limiti - serie di 4 punti a valori misti")
{
  std::vector<double> x{1.0, 2.0, 3.0, 4.0};
  std::vector<double> y{6.0, 5.1, -2.2, -5.1};
  pf::dati_grafico dg{"test", "iterazioni", "energia", y, x};
  pf::limiti_grafico lg{pf::calcolo_limiti(dg)};
  CHECK(lg.x_min == doctest::Approx(0.0).epsilon(1e-6));
  CHECK(lg.x_max == doctest::Approx(9.0).epsilon(1e-6));
  CHECK(lg.y_min == doctest::Approx(-10.1).epsilon(1e-6));
  CHECK(lg.y_max == doctest::Approx(11.0).epsilon(1e-6));
}

TEST_CASE("testo calcolo_limiti - un solo punto")
{
  std::vector<double> x{1.0};
  std::vector<double> y{11.0};
  pf::dati_grafico dg{"test", "iterazioni", "energia", y, x};
  CHECK_NOTHROW(pf::calcolo_limiti(dg));
  pf::limiti_grafico lg{pf::calcolo_limiti(dg)};
  CHECK(lg.x_min == doctest::Approx(0.0).epsilon(1e-6));
  CHECK(lg.x_max == doctest::Approx(6.0).epsilon(1e-6));
  CHECK(lg.y_min == doctest::Approx(6.0).epsilon(1e-6));
  CHECK(lg.y_max == doctest::Approx(16.0).epsilon(1e-6));
}

TEST_CASE("testo calcolo_limiti - vettori entrambi vuoti")
{
  std::vector<double> x(0);
  std::vector<double> y(0);
  REQUIRE(x.empty());
  REQUIRE(y.empty());
  pf::dati_grafico dg{"test", "iterazioni", "energia", y, x};
  CHECK_THROWS(pf::calcolo_limiti(dg));
}

TEST_CASE("testo calcolo_limiti - solo vettore x vuoto")
{
  std::vector<double> x(0);
  REQUIRE(x.empty());
  std::vector<double> y{3.2, 2.1};
  pf::dati_grafico dg{"test", "iterazioni", "energia", y, x};
  CHECK_THROWS(pf::calcolo_limiti(dg));
}

TEST_CASE("testo calcolo_limiti - solo vettore y vuoto")
{
  std::vector<double> x{0.0, 1.0, 2.0};
  std::vector<double> y(0);
  REQUIRE(y.empty());
  pf::dati_grafico dg{"test", "iterazioni", "energia", y, x};
  CHECK_THROWS(pf::calcolo_limiti(dg));
}

TEST_CASE(
    "testo calcolo_limiti - vettori con dimensioni non nulle ma differenti")
{
  std::vector<double> x{1.0, 2.0};
  std::vector<double> y{3.8};
  pf::dati_grafico dg{"test", "iterazioni", "energia", y, x};
  CHECK_THROWS(pf::calcolo_limiti(dg));
}

TEST_CASE("testo salva_grafico_file")
{
  std::filesystem::path file{
      "/home/mariavittoria/hopfield_esame/grafico_test.png"};
  std::vector<double> x{0.0, 1.0, 2.0};
  std::vector<double> y{2.2, 1.5, -1.4};
  pf::dati_grafico dg{"test", "iterazioni", "energia", y, x};
  CHECK_NOTHROW(pf::salva_grafico_file(dg, file));
  CHECK(std::filesystem::exists(file));
  CHECK(std::filesystem::file_size(file) > 0);
  std::filesystem::remove(file);
}

TEST_CASE(
    "testo show_grafico_finestra - verifico che non vengano lanciate eccezioni")
{
  std::vector<double> x{0.0, 1.0, 2.0};
  std::vector<double> y{2.2, 1.5, -1.4};
  pf::dati_grafico dg{"test", "iterazioni", "energia", y, x};
  CHECK_NOTHROW(pf::show_grafico_finestra(dg));
}
