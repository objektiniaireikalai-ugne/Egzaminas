# Papildoma užduotis – asociatyvūs konteineriai ir std::string

Programa nuskaito tekstą iš failo `tekstas.txt`, suskaičiuoja žodžių pasikartojimus, sudaro cross-reference lentelę (kurios eilutėse žodis paminėtas) ir išrenka URL adresus. Rezultatai įrašomi į `rezultatai.txt`, o rasti URL atspausdinami ekrane.

## Naudojami konteineriai ir bibliotekos

* `std::map<std::string, int>` – asociatyvus konteineris žodžių dažnumui skaičiuoti (paieška ir įterpimas O(log n)).
* `std::map<std::string, std::vector<int>>` – cross-reference lentelei (žodis → eilučių numeriai).
* `std::regex` ir `std::sregex_iterator` – URL adresų atpažinimui (pilni `https://...` ir sutrumpinti `www....`, `domenas.lt/.xyz` ir kt.).
* `std::istringstream` – eilutės skaidymui į žodžius.

## Kaip veikia programa

1. **`Skiryba()`** – nuo žodžio pradžios ir pabaigos nuima skyrybos ženklus (kablelius, taškus, skliaustus ir kt.), bet palieka UTF-8 baitus (`>= 128`), kad nebūtų sugadintos lietuviškos raidės.
2. **`Mazosios()`** – ASCII ir lietuviškas didžiąsias raides (`Ą, Č, Ę, Ė, Į, Š, Ų, Ū, Ž`) paverčia mažosiomis, kad tas pats žodis būtų skaičiuojamas vienodai.
3. **Filtravimas** – praleidžiami tušti ir vieno simbolio žodžiai (pvz., santrumpos `m.`, `e.`, `t.`, `y.` po skyrybos nuėmimo).
4. **Dažnumas ir eilutės** – žodis įtraukiamas į `ZodziuKiekiai` ir į `CrossReference` (eilutės numeris pridedamas tik kartą į tą pačią eilutę).
5. **URL išrinkimas** – `std::regex` randa visus URL, o nuo galo nuimami galiniai skyrybos ženklai (`.`, `,`, `;`, `)`, `]`, `}`).
6. **Išvestis** – į `rezultatai.txt` įrašomi žodžiai, pasikartoję daugiau nei 1 kartą, cross-reference lentelė ir rastų URL sąrašas; URL taip pat spausdinami terminale.

## Paleidimas
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/programa
```
Arba per Code::Blocks: atidaryti `main.cpp` projekte, į `.exe` aplanką (`bin/Debug`) įdėti `tekstas.txt` ir paleisti.

## Rezultatai

### Terminalo išvestis (rasti URL):
<img width="1179" height="283" alt="58eda7e3-6612-48cd-914e-b7bfbe361cd4" src="https://github.com/user-attachments/assets/61c22554-7b08-40f5-89e9-b1879b0e5da4" />

### Žodžių dažnumas (rezultatai.txt pradžia):
<img width="637" height="601" alt="5fe924d5-80eb-4294-a528-3e6c8d78df31" src="https://github.com/user-attachments/assets/0d42e465-10c8-4b62-96e9-86d87fda6263" />

### Cross-reference lentelė:
<img width="609" height="562" alt="eacfcd58-326e-46aa-9648-f12d7ceabb43" src="https://github.com/user-attachments/assets/c9d70173-4c8e-4fac-a403-56d8107f0229" />

### Rasti URL faile:
<img width="1260" height="172" alt="aa9d5dfb-42d0-431d-8634-8ac3e1a37c47" src="https://github.com/user-attachments/assets/0593d275-7cbd-404f-9373-60a108ccfe4c" />

## Išvados

Asociatyvus konteineris `std::map` yra žymiai efektyvesnis nei sekos konteineriai (`std::vector` ar `std::list`) sprendžiant žodžių dažnumo skaičiavimo ir paieškos uždavinius, nes elementai laikomi surūšiuoti pagal raktą ir operacijos atliekamos O(log n) laiku. Cross-reference lentelei patogiai panaudotas antras `std::map`, saugantis eilučių numerių vektorius. URL atpažinimui sėkmingai pritaikyta `std::regex` biblioteka, leidžianti vienu metu rasti tiek pilnus, tiek sutrumpintus adresus. UTF-8 baitų tikrinimas užtikrino, kad lietuviškos raidės nebūtų pašalintos kaip skyrybos ženklai.
