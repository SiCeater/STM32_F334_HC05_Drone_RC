
#include "remote_routine.h"

/**
 * @brief fonction de lancement de la routine de la télécommande
 */
void routine_launch()
{
    __HAL_TIM_CLEAR_IT(&htim3,TIM_FLAG_UPDATE); // on abaisse le flag de fin du timer 1
    HAL_TIM_Base_Start_IT(&htim3); // autorisation des IT et lancement du timer 1
}

/**
 * @brief routine de la télécommande appelée toute les 10ms sur interruption du timer 3
 * @param htim 
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) // SP de la routine d'interruption 
{
    uint16_t X_value_droit=0;
    uint16_t Y_value_droit=0;
    uint16_t X_value_gauche=0;
    uint16_t Y_value_gauche=0;
    int8_t value_normalized=0;

    tableau_envoi[5]=0;
    tableau_envoi[6]=0;
    
    if (HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_10)==GPIO_PIN_RESET) // bouton joystick droit
    {
        tableau_envoi[5]=1;
    }
    
    if (HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_3)==GPIO_PIN_RESET) // bouton joystick gauche
    {
        tableau_envoi[6]=1;
    }

    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, 5);
    X_value_droit = HAL_ADC_GetValue(&hadc1)+RX_OFF;
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, 5);
    Y_value_droit = HAL_ADC_GetValue(&hadc1)+RY_OFF;
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, 5);
    X_value_gauche = HAL_ADC_GetValue(&hadc1)+LX_OFF;
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, 5);
    Y_value_gauche = HAL_ADC_GetValue(&hadc1)+LY_OFF;

    value_normalized=(int)round(X_value_droit*(200.0/4096));
    tableau_envoi[1]=value_normalized;

    value_normalized=(int)round(Y_value_droit*(200.0/4096));
    tableau_envoi[2]=value_normalized; // on regle la derive

    value_normalized=(int)round(X_value_gauche*(200.0/4096));
    tableau_envoi[3]=value_normalized; // on regle la derive

    value_normalized=(int)round(Y_value_gauche*(200.0/4096));
    tableau_envoi[4]=value_normalized;

    HAL_UART_Transmit(&huart1,tableau_envoi,7,1000);

    if(debug)
        affiche_debug(); // debug

}