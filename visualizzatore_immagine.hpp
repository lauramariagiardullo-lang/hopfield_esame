#ifndef PF_VISUALIZZATORE_IMMAGINE_HPP
#define PF_VISUALIZZATORE_IMMAGINE_HPP
#include "immagine.hpp"
#include "plstream.h"
#include <algorithm>

namespace pf {
class Visualizzatore_Immagine
{
  sf::Texture texture_originale_;
  sf::Texture texture_binarizzata_;
  sf::Sprite sprite_originale_;
  sf::Sprite sprite_binarizzata_;

 public:
  explicit Visualizzatore_Immagine(Immagine const& img);

  void show_image(sf::RenderWindow& window) const;

  void gestione_finestra(sf::RenderWindow& window,
                         Visualizzatore_Immagine const& view);
};

sf::Vector2f calcolo_posizione_binarizzata(sf::Vector2f posizione_originale,
                                           sf::Vector2u dimensioni_originale,
                                           std::size_t larghezza_finestra,
                                           float scala);
struct dati_grafico
{
  std::string titolo;
  std::string etichetta_asse_x;
  std::string etichetta_asse_y;
  std::vector<double> dati_y;
  std::vector<double> dati_x;
};

struct limiti_grafico
{
  PLFLT x_min;
  PLFLT x_max;
  PLFLT y_min;
  PLFLT y_max;
};

limiti_grafico calcolo_limiti(dati_grafico const& dg);

void plot_grafico(dati_grafico const& dati, plstream& plot);

void show_grafico_finestra(dati_grafico const& dati);

void salva_grafico_file(dati_grafico const& dati,
                        std::filesystem::path const& file_grafico);

} // namespace pf

#endif