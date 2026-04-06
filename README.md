# Monitoramento de Equipamentos com ESP32

Este projeto monitora variáveis elétricas, como a corrente, utilizando o ESP32 e envia os dados a um servidor web via websockets. O sistema é flexível para novas variáveis no futuro.

## Como começar

1. **Instale o suporte à placa ESP32:**
   - Abra o Arduino IDE
   - Vá em `Arquivo > Preferências`
   - No campo "URLs adicionais para Gerenciadores de Placas" adicione:
     `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
   - Depois, vá em `Ferramentas > Placa > Gerenciador de Placas` e instale o pacote "esp32" da Espressif

2. **Abra o projeto:**
   - Abra esta pasta (ou apenas o arquivo `main.ino`) como sketch no Arduino IDE.
   - Certifique-se de que o arquivo se chama exatamente `main.ino`

3. **Selecione a placa ESP32:**
   - Vá em `Ferramentas > Placa` e escolha o modelo do seu ESP32

4. **Compile e envie para o ESP32:**
   - Clique em `Verificar` para compilar e `Carregar` para gravar a placa

---
Adicione suas funcionalidades no `setup()` e `loop()` no arquivo `main.ino` conforme necessário para o seu projeto.