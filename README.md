<img width=100% src="https://capsule-render.vercel.app/api?type=waving&color=5050D6&height=120&section=header"/>

# 🌞 Controle Dinâmico de Servo Contínuo com Sensor de Luminosidade BH1750

Este projeto utiliza o sensor **BH1750** para medir a intensidade luminosa e ajustar dinamicamente a velocidade e direção de um **servo motor contínuo (SG90 modificado)**, em uma **Raspberry Pi Pico**.  
A ideia é que o servo reaja conforme o nível de luz ambiente detectado, girando mais rápido para um lado em baixa luminosidade e para o outro em alta luminosidade.

#
<p align="center">
    <img src="files\exemplo.gif" alt="exemplo em vídeo">
</p>

> _Projeto em funcionamento._



## 🛠️ Componentes Utilizados
- Raspberry Pi Pico / Pico W  
- Sensor de luminosidade BH1750 (I2C)  
- Servo motor contínuo (SG90 modificado)  
- Jumpers e protoboard  

---

## 📐 Funcionamento
- O **BH1750** mede a intensidade da luz em lux.  
- O valor lido é convertido em uma velocidade proporcional para o servo:  
  - **~0 lux → velocidade máxima anti-horária**  
  - **~100 lux → servo parado (neutro)**  
  - **~200 lux → velocidade máxima horária**  
- Uma **zona morta (±10%)** foi implementada para evitar oscilações perto do ponto neutro.  

---

## 📂 Estrutura do Código
- **Leitura do BH1750 via I2C** → retorna a luminosidade em lux.  
- **Controle PWM do servo contínuo** → mapeia lux para velocidade (-100% a +100%).  
- **Loop principal** → ajusta continuamente o servo conforme a luz ambiente.  