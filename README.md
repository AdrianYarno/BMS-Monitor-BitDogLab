BMS Monitor - Sistema de Alerta Térmico
Este projeto simula um monitor de temperatura para sistemas de baterias (BMS), utilizando o microcontrolador RP2040. O sistema monitora a temperatura em tempo real e aciona alertas visuais e sonoros caso o limite de segurança seja ultrapassado.

🛠️ Hardware Utilizado (Simulado)
Placa: Raspberry Pi Pico W (BitDogLab) 
Sensores: Joystick Analógico (simulando sensor de temperatura via ADC) 
Saídas: Display LCD 16x2 I2C, LEDs (Verde/Vermelho) e Buzzer 

🚀 Funcionalidades
Leitura Contínua: Monitoramento da temperatura via entrada analógica (GP26).
Interface Visual: Exibição da temperatura atual no LCD.

Sistema de Alerta:
Abaixo de 60°C: LED Verde ligado (Operação Normal).
Acima de 60°C: LED Vermelho ligado e Buzzer ativado (Alerta de Sobreaquecimento).

📋 Como executar
Acesse o projeto no Wokwi: https://wokwi.com/projects/460677297471989761
Clique no botão Play para iniciar a simulação.
Utilize o Joystick (eixo vertical) para alterar a temperatura simulada e observar a mudança de estado dos LEDs e do Buzzer.
