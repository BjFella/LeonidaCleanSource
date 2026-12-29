# Every server, website and address in this project

Found by searching the whole loader, both menus, GoodLoader with its mod hosts, and all files that came with the menu.
Keys and tokens that are in the original are only named here by what they are for; their values are not written down.

## 1. What the online mode talks to

| Address | What for | Where in the source |
|---|---|---|
| `wanda227.mikrus.xyz`, UDP port 30227 | The server of VI2GETHER, the online mode | `src/loader/online_client.c`: `open_online_connection` |
| `157.180.59.31`, UDP port 4982 | The same service under a fixed address, taken when the name above does not work | `src/loader/online_client.c`: `open_online_connection`, `online_client_tick` |
| `v2g.goodfeelings.cc`, port 443 (TLS) | The same connection through a WebSocket, for networks that block UDP; local side on port 20227 | `src/loader/online_client.c`: `start_server_transport`, `websocket_tunnel_thread` |
| `https://v2g.goodfeelings.cc/av/` and `/avs/` | Pictures of the other players | `src/loader/login.c`: `download_avatars_thread`; `src/loader/online_client.c`: `fetch_player_avatars_thread` |
| `https://cdn.discordapp.com/avatars/<id>/<picture>.png?size=128` | Your own Discord picture after signing in | `src/loader/login.c`: `request_account_avatar` |
| `https://cdn.discordapp.com/embed/avatars/<0-5>.png` | Discord's standard picture for accounts without one | the same |
| `discord.gg/...` | Not opened: only checked, so that a translation cannot carry a foreign invitation | `src/loader/language.c`: `load_language_file` |

The sign-in is kept in `/data/leonida/config/vi2gether.login` and `vi2gether.acc`. Those files are personal: do not pass them on.

## 2. What the phone browser in the game talks to

| Address | What for | Where in the source |
|---|---|---|
| `https://html.duckduckgo.com/html/?q=` | Search | `src/loader/web_browser.c`: `load_web_page` |
| `duckduckgo.com/l/?` | Not opened: the real address is taken out of DuckDuckGo's links | `src/loader/web_browser.c`: `resolve_link_url` |
| `https://www.bing.com/search?q=` | Search, when DuckDuckGo gives nothing | `src/loader/web_browser.c`: `load_web_page` |
| any page the player opens | The browser itself | the same |
| `https://www.rockstargames.com/newswire` | Bookmark | tables of the menu, `exact/menu/data*.s` |
| `https://news.ycombinator.com/` | Bookmark | the same |
| `https://lite.cnn.com/` | Bookmark | the same |
| `https://en.m.wikipedia.org/` | Bookmark | the same |
| `https://goodfeelings.cc` | Bookmark, and shown as text in the menu | the same; `src/menu/menu_draw.c`: `draw_menu_frame` |
| `http://example.com/` | Test page | `src/menu/phone_browser.c`: `build_local_browser_page` |

## 3. Only in your own network

| Address | What for | Where in the source |
|---|---|---|
| `8.8.8.8`, port 53 | Nothing is sent: the connection is only prepared to learn the console's own address | `src/loader/airplay_or_streams.c`: `start_airplay_receiver` |
| `224.0.0.251`, port 5353 (mDNS) | Announces the AirPlay receiver, so that a phone finds it | `src/loader/airplay_or_streams.c` |
| port 9021 of the console | Where a PS5 payload is sent to | the ELF loader of the console, not a part of this |
| the PC of LeonidaWebServer, port 9050 | Optional: a program on your PC that draws full websites for the phone browser | `/data/leonida/webrender.cfg`; `src/loader/web_browser.c` |
| the addresses in `/data/leonida/tv.m3u` and `mods/tv/m3u` | Television channels you enter yourself; none come with the menu | `src/loader/television.c`: `load_tv_channel_list`, `load_tv_playlists` |

## 4. LeonidaWebServer, the optional program for the PC (not a part of the ELF)

| Address | What for |
|---|---|
| `https://duckduckgo.com/` | Start page and search |
| `https://googlechromelabs.github.io/chrome-for-testing/last-known-good-versions-with-downloads.json` | Looks up which Chrome to fetch |
| `https://storage.googleapis.com/chrome-for-testing-public/` | Fetches that Chrome |

## 5. Text only, never opened

| Address | Where |
|---|---|
| `www.semjases.com` | Shown in the menu, `src/menu/menu_draw.c`: `draw_menu_frame` |
| `https://github.com/<project>/releases` | GoodLoader's hint where to get a newer mod |
| `https://streams.videolan.org/upload/`, `ffmpeg.org` | Messages inside of FFmpeg |
| `https://curl.se/docs/caextract.html`, `https://raw.githubusercontent.com/mozilla-firefox/firefox/.../certdata.txt` | Note at the top of the built-in list of root certificates |
| `microsoft.com`, `opensource.org/licenses/OFL-1.1` | Inside a font that GoodLoader carries |
| `flash.net` | No website: the name of a Flash class |

## 6. Where parts of this project come from

| Address | What |
|---|---|
| https://github.com/ps5-payload-dev/sdk | PS5 payload SDK 0.50 (GPL-3.0), in `toolchain/ps5-payload-sdk` |
| https://github.com/llvm/llvm-project | clang and lld 23.1.6 (Apache-2.0 with LLVM exceptions), in `toolchain/llvm` |
| https://www.python.org | Python (PSF licence), in `toolchain/python` |
| https://github.com/modpapi/scripthook-vi and https://github.com/VI-MP/natives | Names of natives (CC BY 4.0) |
| https://github.com/OnlyMoisties/gta6-native-db | Names of natives, for comparison |
| https://github.com/xS3Cx/Leonida-SDK-PS5 | Named in the documents of the menu |
| https://ffmpeg.org, https://www.lua.org, https://luau.org, https://bearssl.org, http://www.libpng.org, https://github.com/mackron/dr_libs, https://github.com/nothings/stb | Libraries inside of the original |
