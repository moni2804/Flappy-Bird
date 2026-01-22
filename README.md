# Flappy Bird pe Arduino (OLED + LED-uri)

Acest proiect reprezintă implementarea unui joc de tip **Flappy Bird** folosind o placă **Arduino Uno**, un **display OLED SSD1306**, un **buton** pentru control și **trei LED-uri** pentru indicarea progresului scorului.

Proiectul a fost realizat în scop **educațional**, pentru exersarea programării pe Arduino și a lucrului cu componente electronice.

---

## Descriere scurtă

Jucătorul controlează pasărea prin apăsarea unui buton, evitând obstacolele afișate pe display-ul OLED.  
Scorul este afișat pe ecran și este indicat suplimentar prin aprinderea LED-urilor în funcție de nivelul atins.

---

## Componente utilizate

- Arduino Uno (sau compatibil)
- Display OLED SSD1306 (128×64, I2C)
- Buton (push-button)
- 3 × LED
- 3 × rezistențe 220Ω (sau 330Ω)
- Breadboard
- Fire de conexiune

---

## Conectare hardware

### OLED SSD1306 (I2C)
- VCC → 5V
- GND → GND
- SDA → A4
- SCL → A5

### Buton (FLAP_BUTTON)
- Un pin → D2
- Pin opus → GND  
(în cod este utilizat `INPUT_PULLUP`, deci nu este necesară rezistență externă)

### LED-uri (scor)
- D8 → Rezistență 220Ω → Anod LED1 → Catod → GND
- D9 → Rezistență 220Ω → Anod LED2 → Catod → GND
- D10 → Rezistență 220Ω → Anod LED3 → Catod → GND

---

## Biblioteci necesare

Pentru compilarea codului sunt necesare următoarele biblioteci:
- `Adafruit_GFX`
- `Adafruit_SSD1306`

Acestea pot fi instalate din **Arduino Library Manager**.

---

## Diferențe față de proiectul de bază

Proiectul pornește de la un exemplu public de joc Flappy Bird pentru Arduino, dar include următoarele modificări și extensii:

- Adăugarea a **3 LED-uri** pentru afișarea progresului scorului.
- Actualizarea corectă a stării LED-urilor în timpul jocului.
- Ajustări ale logicii de scor pentru o funcționare mai stabilă.
- Adaptarea proiectului pentru utilizare educațională.

---

##  Credits / Acknowledgements

Acest proiect este **inspirat și adaptat** din următorul repository public:

https://github.com/Panorama-xd/Codigos-y-diagramas-xd/tree/main/Flappy_Bird

Autorul proiectului original nu a specificat o licență pentru codul sursă.  
Din acest motiv, acest repository:

- nu include un fișier LICENSE,
- nu este destinat reutilizării comerciale,
- este publicat exclusiv în scop educațional.

Toate drepturile asupra implementării originale aparțin autorului sursă.  
Modificările și extensiile au fost realizate de mine pentru un proiect școlar.

---

## Notă finală

Acest proiect are scop didactic și demonstrativ.  
Dacă dorești să reutilizezi codul, te rugăm să consulți și proiectul original menționat mai sus.
