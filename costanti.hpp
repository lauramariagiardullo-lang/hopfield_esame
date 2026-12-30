#ifndef PF_COSTANTI_HPP
#define PF_COSTANTI_HPP
#include <cstddef>
#include <filesystem>

namespace pf {
inline constexpr std::size_t altezza_immagine                     = 30;
inline constexpr std::size_t larghezza_immagine                   = 30;
inline constexpr double rapporto_max_lati_img_orginale            = 7.0;
inline constexpr float scala_visualizzazione_immagine_binarizzata = 15.f;
inline constexpr int N_neuroni     = altezza_immagine * larghezza_immagine;
inline constexpr int limite_colore = 127;
inline const std::filesystem::path directory_progetto{"/home/mariavittoria"};
inline const std::filesystem::path path_cartella_immagini{
    "immagini_addestramento_rete"};
inline const std::filesystem::path path_file_matrice_pesi{"matrice_hebb.txt"};
inline const std::filesystem::path path_file_grafico_energia{
    "grafico_energia.png"};
inline constexpr int N_immagini_usate_per_addestramento{11};
} // namespace pf

#endif