#include "debug.h"

/**
 * @brief affichage des données envoyées par la télécommande sur l'UART 2
 * 
 */
void affiche_debug ()
{
    char retour_ligne [1]={13};
    char tab_uart_debug [50]={0};
    sprintf(tab_uart_debug,"X_D:%3d Y_D:%3d X_G:%3d Y_G:%3d B_D:%d B_G:%d",tableau_envoi[1],tableau_envoi[2],tableau_envoi[3],tableau_envoi[4],tableau_envoi[5],tableau_envoi[6]);
    HAL_UART_Transmit(&huart2,(uint8_t*)retour_ligne,1,1000);
    HAL_UART_Transmit(&huart2,(uint8_t*)tab_uart_debug,43,1000);
}