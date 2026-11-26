# Solaran Loader UI

Template di interfaccia per un "loader", costruito su [Dear ImGui](https://github.com/ocornut/imgui) 1.89.2
con backend Win32 + DirectX 11.

![screenshot](docs/screenshot.png)

## Cos'è (e cosa non è)

Questo repository contiene **solo l'interfaccia grafica**. Non c'è alcuna logica dietro i
controlli: i toggle del menu (`Spoof disk`, `Change ID`, `Clean logs`, `Spoof IPv4`,
`Reparation`, `HWID Spoof`, ...) scrivono in un array di `bool` che non viene mai letto da
nessuna parte, e il pulsante "Run spoofer" cambia soltanto quale animazione viene mostrata.

Il programma non tocca il disco, il registro, la rete o alcun dispositivo: disegna una finestra.
È pensato come base grafica da riempire con la propria logica.

### Login

Il controllo delle credenziali è un segnaposto hard-coded in `main.cpp`:

| Campo | Valore |
|---|---|
| Login | `Lyapos` |
| Password | qualsiasi testo non vuoto |

La password non viene mai confrontata.

## Cosa contiene

| Percorso | Contenuto |
|---|---|
| `imgui*.cpp/h` | Dear ImGui 1.89.2 **modificato** (vedi sotto) |
| `backends/` | Backend ufficiali Dear ImGui, non modificati |
| `examples/example_win32_directx11/` | Il loader vero e proprio |
| `examples/example_win32_directx11/main.cpp` | Macchina a stati: login → caricamento → menu |
| `examples/example_win32_directx11/main.h` | Animazioni, caricamento texture, blur della finestra |
| `examples/example_win32_directx11/imgui_settings.h` | Palette, stile, helper di animazione |
| `examples/example_win32_directx11/image.h` | Immagini PNG incorporate come array di byte (7 MB) |
| `examples/example_win32_directx11/Fonts.h` | Font incorporati (6,7 MB) |

### Modifiche al core di Dear ImGui

Il core **non** è vanilla, quindi non è aggiornabile con un semplice merge da upstream:

- `imgui.h` / `imgui_widgets.cpp` — aggiunti i widget `Function()`, `LoadingButton()` e una
  `InputTextEx()` con icona e placeholder
- `imgui_draw.cpp` — aggiunto un parser di colore inline: `^0`...`^8` nel testo cambiano colore
  a metà stringa (tabella colori intorno alla riga 4557)

## Build

Serve Visual Studio 2022 con il carico di lavoro "Sviluppo di applicazioni desktop con C++"
e un Windows SDK 10.

```
msbuild examples\example_win32_directx11\example_win32_directx11.vcxproj /p:Configuration=Release /p:Platform=x64
```

Oppure si apre `examples/imgui_examples.sln` in Visual Studio e si compila.

### Nota sul caricamento delle immagini

Le versioni originali di questo template usavano `D3DX11CreateShaderResourceViewFromMemory()`,
che fa parte del DirectX SDK di giugno 2010 — deprecato da anni e non più installabile insieme
ai Windows SDK moderni. Qui è stato sostituito da un decoder basato su **WIC**
(`CreateSRVFromMemory()` in `main.h`), che usa solo `windowscodecs.lib` dal Windows SDK e non
richiede dipendenze esterne.

## Licenze e crediti

- **Dear ImGui** — MIT, Copyright (c) 2014-2023 Omar Cornut. Vedi [`LICENSE.txt`](LICENSE.txt).
- **Template UI** — il design dell'interfaccia, le animazioni e i widget custom non sono opera
  mia: il codice originale è attribuito a **Lyapos** (vedi la classe `loading_by_lyapos` in
  `main.h` e il login hard-coded). Se sei l'autore e vuoi che questo repository venga rimosso
  o che l'attribuzione cambi, apri una issue.
