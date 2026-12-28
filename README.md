# BYRAMJEE_MENICOT_projet_bs

Ce projet consiste à résoudre numériquement l’équation de Black–Scholes pour une option européenne de vente (put) et une option européenne d’achat (call). Le programme calcule le prix de l’option à la date initiale pour des prix de sous-jacent compris entre 0 et \(L\).

Deux méthodes sont étudiées : le schéma de Crank–Nicolson appliqué à l’EDP complète et un schéma implicite appliqué à une EDP réduite obtenue par changement de variables. Les résultats des deux méthodes sont affichés avec SDL3, ainsi que l’erreur entre les courbes.

Les paramètres numériques sont \(T=1\), \(r=0{,}1\), \(\sigma=0{,}1\), \(K=100\), \(L=300\), avec 1000 intervalles en temps et en espace.



Pour que nos parties s’assemblent facilement, je propose que les deux solveurs reçoivent une référence const Option& et renvoient un std::vector<double> contenant les valeurs calculées de \(C(0,S_j)\). La grille est commune : \(S_j=j\Delta S\), avec \(N=1000\).
