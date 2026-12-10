# 🛡️ Sistema de Monitoramento de Perímetro e Controle de Acesso (Smart Rack)

Protótipo embarcado desenvolvido em **C++ (Arduino)** para simular uma camada de segurança física, telemetria e resposta automatizada em ambientes críticos de infraestrutura de TI (como racks de rede e salas de servidores).

---

## 🎯 Objetivo do Projeto

Validar na prática o ciclo completo de sistemas embarcados em tempo real (**Sensoriamento ➔ Processamento/Telemetria ➔ Atuação Eletromecânica**), detectando aproximações não autorizadas no perímetro e acionando bloqueios físicos e alertas audiovisuais imediatos.

---

## ⚙️ Funcionalidades

- **Monitoramento Contínuo de Perímetro:** Leitura constante de distância através de sensor ultrassônico para identificar presença próxima ao equipamento.
- **Sinalização Visual de Status:**
  - 🟢 **LED Verde:** Operação normal / perímetro seguro.
  - 🔴 **LED Vermelho:** Alerta de violação de perímetro detectada.
- **Alerta Sonoro:** Acionamento de buzzer ativo/passivo em caso de aproximação crítica.
- **Atuação Mecânica (Trava Física):** Movimentação automatizada de micro servo motor simulando o acionamento de uma trava ou barreira física de acesso.
- **Telemetria via Porta Serial:** Envio de logs e medições em tempo real para o Monitor Serial (`9600 baud`).

---

## 🧩 Componentes Utilizados

- **1x** Placa Arduino UNO
- **1x** Sensor Ultrassônico HC-SR04
- **1x** Micro Servo Motor SG90
- **1x** LED Verde + Resistor (220Ω ou 330Ω)
- **1x** LED Vermelho + Resistor (220Ω ou 330Ω)
- **1x** Buzzer
- **1x** Protoboard e Jumpers macho-macho / macho-fêmea

---

## 🔌 Mapa de Conexões (Pinagem)

| Componente | Pino do Componente | Pino no Arduino UNO | Função |
| :--- | :---: | :---: | :--- |
| **Sensor HC-SR04** | `VCC` | `5V` | Alimentação |
| **Sensor HC-SR04** | `GND` | `GND` | Referência (Terra) |
| **Sensor HC-SR04** | `TRIG` | `D9` | Disparo do pulso ultrassônico |
| **Sensor HC-SR04** | `ECHO` | `D10` | Leitura do eco de retorno |
| **Micro Servo SG90** | `Sinal (Laranja/Amarelo)` | `D6` | Controle PWM da trava mecânica |
| **Micro Servo SG90** | `VCC / GND` | `5V / GND` | Alimentação do atuador |
| **LED Verde** | `Anodo (+)` | `D4` | Indicador de status seguro |
| **LED Vermelho** | `Anodo (+)` | `D5` | Indicador de status de alerta |
| **Buzzer** | `Positivo (+)` | `D3` | Alerta sonoro de intrusão |

---

## 🚀 Como Executar

1. Faça o clone deste repositório ou baixe o arquivo `.ino`:
   ```bash
   git clone [https://github.com/SEU-USUARIO/monitor-acesso-rack.git](https://github.com/SEU-USUARIO/monitor-acesso-rack.git)

```

2. Monte o circuito na protoboard seguindo a tabela de pinagem acima.
3. Abra o código na **Arduino IDE**, selecione a placa **Arduino UNO** e a respectiva porta **COM**.
4. Clique em **Upload** para gravar o firmware na placa.
5. Abra o **Serial Monitor** configurado em **9600 baud** para acompanhar as leituras de distância e os eventos de alerta em tempo real.

---

## 🔮 Próximas Evoluções (Roadmap)

* [ ] Integração com módulo RFID (MFRC522) para liberação autenticada por crachá/tag.
* [ ] Adição de sensor de temperatura e umidade (DHT11/DHT22) para monitoramento térmico do rack.
* [ ] Migração para ESP32 com envio de alertas e telemetria via Wi-Fi/MQTT para dashboard web.

---

## 👩‍💻 Autora

Desenvolvido por **Maria Luiza Tripudi Cruz** — Estudante de Engenharia da Computação.

```

*(Dica: na seção **Como Executar**, lembre-se apenas de trocar `SEU-USUARIO/monitor-acesso-rack` pelo link exato do seu repositório quando colar lá no GitHub).*

```
