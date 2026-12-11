#include "visualizzatore_immagine.hpp"

namespace pf {

Visualizzatore_Immagine::Visualizzatore_Immagine(Immagine const& img)
{
  auto size{img.size_originale()};
  if (!texture_originale_.create(static_cast<unsigned int>(size.width),
                                 static_cast<unsigned int>(size.height))) {
    throw std::runtime_error(
        "impossibile creare la texture dell'immagine originale");
  }

  if (!texture_binarizzata_.create(larghezza_immagine, altezza_immagine)) {
    throw std::runtime_error(
        "impossibile creare la texture dell'immagine binarizzata");
  }
  image_4campi conversione{img.conversione_openCV_to_SFML()};
  texture_originale_.update(conversione.image_originale_4campi.data);
  texture_binarizzata_.update(conversione.image_binarizzata_4campi.data);
  sprite_originale_.setTexture(texture_originale_);
  sprite_binarizzata_.setTexture(texture_binarizzata_);
  sprite_binarizzata_.setScale(scala_visualizzazione_immagine_binarizzata,
                               scala_visualizzazione_immagine_binarizzata);
}

void Visualizzatore_Immagine::show_image(sf::RenderWindow& window) const
{
  window.clear();
  window.draw(sprite_originale_);
  window.draw(sprite_binarizzata_);
  window.display();
}

void Visualizzatore_Immagine::gestione_finestra(
    sf::RenderWindow& window, Visualizzatore_Immagine const& view)
{
  sf::Clock clock;
  while (window.isOpen() && clock.getElapsedTime().asSeconds() < 2.f) {
    sf::Event event;
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        window.close();
      }
    }
    sf::Vector2f posizione_originale{30.f, 50.f};
    sf::Vector2f posizione_binarizzata{calcolo_posizione_binarizzata(
        posizione_originale, texture_originale_.getSize(), window.getSize().x,
        scala_visualizzazione_immagine_binarizzata)};
    sprite_originale_.setPosition(posizione_originale);
    sprite_binarizzata_.setPosition(posizione_binarizzata);
    view.show_image(window);
  }
};

sf::Vector2f calcolo_posizione_binarizzata(sf::Vector2f posizione_originale,
                                           sf::Vector2u dimensioni_originale,
                                           std::size_t larghezza_finestra,
                                           float scala)
{
  float larghezza_originale = static_cast<float>(dimensioni_originale.x);
  float altezza_originale   = static_cast<float>(dimensioni_originale.y);
  float spazio_disponibile  = static_cast<float>(larghezza_finestra)
                            - (posizione_originale.x + larghezza_originale);
  auto posizione_binarizzata_x =
      posizione_originale.x + larghezza_originale
      + (spazio_disponibile - larghezza_immagine * scala) / 2.f;
  auto posizione_binarizzata_y =
      posizione_originale.y
      + (altezza_originale - altezza_immagine * scala) / 2.f;
  return {posizione_binarizzata_x, posizione_binarizzata_y};
}

void plot_grafico(dati_grafico const& dg, plstream& plot)
{
  PLINT N_punti{static_cast<PLINT>(dg.dati_y.size())};
  limiti_grafico lg{calcolo_limiti(dg)};
  plot.init();
  plot.env(lg.x_min, lg.x_max, lg.y_min, lg.y_max, 0, 1);
  plot.lab(dg.etichetta_asse_x.data(), dg.etichetta_asse_y.data(),
           dg.titolo.data());
  plot.line(N_punti, dg.dati_x.data(), dg.dati_y.data());
};

limiti_grafico calcolo_limiti(dati_grafico const& dg)
{
  if (dg.dati_x.empty() || dg.dati_y.empty()) {
    throw std::runtime_error("dati grafico non forniti");
  }
  if (dg.dati_x.size() != dg.dati_y.size()) {
    throw std::runtime_error("formato dati grafico non corretto");
  }
  PLFLT x_max{*std::max_element(dg.dati_x.begin(), dg.dati_x.end()) + 5};
  PLFLT y_max{*std::max_element(dg.dati_y.begin(), dg.dati_y.end()) + 5};
  PLFLT x_min{0.0};
  PLFLT y_min{*std::min_element(dg.dati_y.begin(), dg.dati_y.end()) - 5};
  limiti_grafico lg{x_min, x_max, y_min, y_max};
  return lg;
}

void show_grafico_finestra(dati_grafico const& dg)
{
  plstream plot;
  plot.sdev("qtwidget");
  plot_grafico(dg, plot);
}

void salva_grafico_file(dati_grafico const& dg,
                        std::filesystem::path const& file_grafico)
{
  plstream plot;
  plot.sdev("png");
  plot.sfnam(file_grafico.string().c_str());
  plot_grafico(dg, plot);
}

} // namespace pf