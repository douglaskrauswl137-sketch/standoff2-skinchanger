#pragma once

#include <string>

inline const std::string& GetEmbeddedIndexHtml()
{
    static const std::string k = [] {
        std::string out;
        out.reserve(10275);
        out.append(R"__UTOPIA__(<!doctype html>
<html lang="ru">

<head>
  <meta charset="utf-8" />
  <meta name="viewport" content="width=device-width,initial-scale=1" />
  <title>UTOPIA</title>
  <link rel="stylesheet" href="styles.css" />
</head>

<body>
  <div class="splash" id="splash">
    <div class="splash-inner">
      <div class="splash-brand">UTOPIA</div>
      <div class="splash-loader" aria-hidden="true"></div>
    </div>
  </div>
  <div class="app">
    <aside class="sidebar">
      <div class="brand">UTOPIA</div>

      <div class="nav-group">
        <div class="nav-label">COMMON</div>
        <button class="nav-item is-active" data-tab="inventory" type="button">
          <span class="nav-ico" aria-hidden="true">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"
              stroke-linejoin="round">
              <path d="M7.5 6.5h9" />
              <path d="M6.5 8.5h11" />
              <path d="M7.2 8.5l.9 12h7.8l.9-12" />
              <path d="M9.5 6.5V5.2c0-.6.5-1.1 1.1-1.1h2.8c.6 0 1.1.5 1.1 1.1v1.3" />
            </svg>
          </span>
          <span class="nav-text">General</span>
        </button>
      </div>

      <div class="nav-group">
        <div class="nav-label">PRESETS</div>
        <button class="nav-item" data-tab="configs" type="button">
          <span class="nav-ico" aria-hidden="true">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"
              stroke-linejoin="round">
              <path d="M4 6h10" />
              <path d="M18 6h2" />
              <path d="M4 12h6" />
              <path d="M14 12h6" />
              <path d="M4 18h12" />
              <path d="M20 18h0" />
              <path d="M14 4v4" />
              <path d="M10 10v4" />
              <path d="M16 16v4" />
            </svg>
          </span>
          <span class="nav-text">Configs</span>
        </button>
      </div>

    </aside>

    <main class="main">
      <header class="topbar">
        <div class="search">
          <input id="searchInput" type="text" placeholder="Search" autocomplete="off" spellcheck="false" />
        </div>
        <div class="top-actions">
          <button class="icon-btn" type="button" title="Minimize" data-action="minimize">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
              <path d="M6.5 12.5h11" />
            </svg>
          </button>
          <button class="icon-btn is-danger" type="button" title="Close" data-action="close">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
              <path d="M7 7l10 10" />
              <path d="M17 7L7 17" />
            </svg>
          </button>
        </div>
      </header>

      <section class="panel is-active" data-panel="inventory">
        <div class="grid" id="cardsGrid"></div>
      </section>

      <section class="panel" data-panel="configs">
        <div class="configs">
          <div class="configs-head">
            <div class="configs-title">Presets</div>
            <div class="configs-actions">
              <button class="btn cfg-head-btn is-primary" id="btnCreatePreset" type="button">
                <span class="cfg-head-ico" aria-hidden="true">
                  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
                    <path d="M12 5v14"/>
                    <path d="M5 12h14"/>
                  </svg>
                </span>
                <span>Create</span>
              </button>
              <button class="btn cfg-head-btn is-secondary" id="btnImportPreset" type="button">
                <span class="cfg-head-ico" aria-hidden="true">
                  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
                    <path d="M12 3v12"/>
                    <path d="M8 11l4 4 4-4"/>
                    <path d="M4 21h16"/>
                  </svg>
                </span>
                <span>Import</span>
              </button>
              <button class="btn cfg-head-btn is-secondary" id="btnExportPreset" type="button">
                <span class="cfg-head-ico" aria-hidden="true">
                  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
                    <path d="M12 21V9"/>
                    <path d="M16 13l-4-4-4 4"/>
                    <path d="M4 3h16"/>
                  </svg>
                </span>
                <span>Export</span>
              </button>
              <input id="presetImport" type="file" accept="application/json" style="display:none" />
            </div>
          </div>
          <div class="configs-list" id="configsList"></div>
        </div>
      </section>
    </main>

    <!-- Add Skin Modal -->
    <div class="modal-overlay" id="addSkinModal">
      <div class="modal">
        <div class="modal-head">
          <div class="modal-title">Add Custom Skin</div>
          <button class="icon-btn" id="closeModal" type="button">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"
              stroke-linejoin="round">
              <path d="M18 6 6 18" />
              <path d="M6 6l12 12" />
            </svg>
          </button>
        </div>
        <div class="modal-body">
          <div class="form-group">
            <label>ID (Unique)</label>
            <input type="text" id="skinId" placeholder="e.g. ak47_custom" />
          </div>
          <div class="form-group">
            <label>Name</label>
            <input type="text" id="skinName" placeholder="e.g. AK-47 | Custom" />
          </div>
          <div class="form-group">
            <label>Category</label>
            <select id="skinCategory">
              <option value="rifle">Rifle</option>
              <option value="sniper">Sniper</option>
              <option value="pistol">Pistol</option>
              <option value="knife">Knife</option>
              <option value="smg">SMG</option>
              <option value="heavy">Heavy</option>
            </select>
          </div>
          <div class="form-group">
            <label>Rarity</label>
            <select id="skinRarity">
              <option value="common">Common</option>
              <option value="uncommon">Uncommon</option>
              <option value="rare">Rare</option>
              <option value="mythical">Mythical</option>
              <option value="legendary">Legendary</option>
              <option value="ancient">Ancient</option>
              <option value="contraband">Contraband</option>
            </select>
          </div>
          <div class="form-group">
            <label>Image Path (Relative or Absolute)</label>
            <input type="text" id="skinImage" placeholder="assets/skins/custom.png" />
          </div>
        </div>
        <div class="modal-foot">
          <button class="btn btn-primary" id="saveNewSkin" type="button">Add Skin</button>
        </div>
      </div>
    </div>

    <div class="modal-overlay" id="renamePresetModal">
      <div class="modal">
        <div class="modal-head">
          <div class="modal-title">Rename Config</div>
          <button class="icon-btn" id="closeRenamePreset" type="button">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"
              stroke-linejoin="round">
              <path d="M18 6 6 18" />
              <path d="M6 6l12 12" />
            </svg>
          </button>
        </div>
        <div class="modal-body">
          <div class="form-group">
            <label>Config name</label>
            <input type="text" id="renamePresetInput" placeholder="Enter new nam)__UTOPIA__");
        out.append(R"__UTOPIA__(e" />
          </div>
        </div>
        <div class="modal-foot">
          <button class="btn" id="cancelRenamePreset" type="button">Cancel</button>
          <button class="btn btn-primary" id="saveRenamePreset" type="button">Save</button>
        </div>
      </div>
    </div>

    <div class="modal-overlay" id="createPresetModal">
      <div class="modal">
        <div class="modal-head">
          <div class="modal-title">Create Config</div>
          <button class="icon-btn" id="closeCreatePreset" type="button">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"
              stroke-linejoin="round">
              <path d="M18 6 6 18" />
              <path d="M6 6l12 12" />
            </svg>
          </button>
        </div>
        <div class="modal-body">
          <div class="form-group">
            <label>Config name</label>
            <input type="text" id="createPresetInput" placeholder="Enter name" />
          </div>
        </div>
        <div class="modal-foot">
          <button class="btn" id="cancelCreatePreset" type="button">Cancel</button>
          <button class="btn btn-primary" id="confirmCreatePreset" type="button">Create</button>
        </div>
      </div>
    </div>

    <div class="modal-overlay" id="deletePresetModal">
      <div class="modal">
        <div class="modal-head">
          <div class="modal-title">Delete Config</div>
          <button class="icon-btn" id="closeDeletePreset" type="button">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"
              stroke-linejoin="round">
              <path d="M18 6 6 18" />
              <path d="M6 6l12 12" />
            </svg>
          </button>
        </div>
        <div class="modal-body">
          <div class="delete-message" id="deletePresetMessage">Are you sure you want to delete this config?</div>
        </div>
        <div class="modal-foot">
          <button class="btn" id="cancelDeletePreset" type="button">Cancel</button>
          <button class="btn btn-danger" id="confirmDeletePreset" type="button">Delete</button>
        </div>
      </div>
    </div>

    <script src="script.js"></script>
</body>

</html>)__UTOPIA__");
        return out;
    }();
    return k;
}

inline const std::string& GetEmbeddedStylesCss()
{
    static const std::string k = [] {
        std::string out;
        out.reserve(22463);
        out.append(R"__UTOPIA__(:root {
  --bg0: #09090e;
  --bg1: #0f0f16;
  --bg2: #0d0d14;
  --side: #050508;
  --stroke: rgba(255, 255, 255, .08);
  --stroke2: rgba(255, 255, 255, .12);
  --text: #e9e9ef;
  --muted: rgba(233, 233, 239, .58);
  --muted2: rgba(233, 233, 239, .38);
  --accent1: #ff4da6;
  --accent2: #b24bf3;
  --accent3: #ff2d55;
  --shadow: 0 16px 40px rgba(0, 0, 0, .55);
  --side-w: 210px;
  --top-h: 72px;
}

@font-face {
  font-family: "UtopiaBrand";
  src: url("skins/ofont.ru_Montserrat.ttf") format("truetype");
  font-weight: 100 900;
  font-style: normal;
  font-display: swap;
}

* {
  box-sizing: border-box
}

html,
body {
  height: 100%
}

body {
  margin: 0;
  font-family: ui-sans-serif, system-ui, -apple-system, "Segoe UI", Roboto, Arial, "Manrope", "Inter", sans-serif;
  color: var(--text);

  background:
    radial-gradient(1200px 900px at 80% 10%, rgba(178, 75, 243, .10), rgba(0, 0, 0, 0) 55%),
    radial-gradient(900px 700px at 20% 92%, rgba(255, 77, 166, .05), rgba(0, 0, 0, 0) 60%),
    linear-gradient(180deg, var(--bg0) 0%, var(--bg1) 100%);
  overflow: hidden;
}

.app,
.sidebar,
.main,
.card,
.nav-item,
.icon-btn,
.search {
  transition: background-color .22s ease, border-color .22s ease, box-shadow .22s ease, transform .22s ease, color .22s ease, opacity .22s ease;
}

.app {
  height: 100%
}

.sidebar {
  position: fixed;
  left: 0;
  top: 0;
  bottom: 0;
  width: var(--side-w);
  padding: 16px;
  background: rgba(0, 0, 0, 0);
  backdrop-filter: blur(10px);
  -webkit-app-region: drag;
}

.brand,
.nav-group,
.nav-item {
  -webkit-app-region: no-drag;
}


.brand {
  font-family: "UtopiaBrand", "Montserrat", "SF Pro Display", "SF Pro Text", -apple-system, BlinkMacSystemFont, "Segoe UI", "Manrope", ui-sans-serif, system-ui, Arial, sans-serif;
  font-weight: 900;
  letter-spacing: 3.2px;
  font-size: 30px;
  line-height: 32px;
  margin: 14px 0 24px;
  text-align: center;
  opacity: .98;
  color: rgba(255, 255, 255, .95);
  text-shadow: 0 2px 10px rgba(0, 0, 0, .55);
}

.nav-group {
  margin-top: 16px
}

.nav-label {
  font-size: 11px;
  letter-spacing: .7px;
  color: rgba(233, 233, 239, .28);
  margin: 0 0 8px;
}

.nav-item {
  width: 100%;
  border: 1px solid transparent;
  background: rgba(255, 255, 255, .04);
  color: rgba(233, 233, 239, .78);
  border-radius: 10px;
  padding: 10px 12px;
  display: flex;
  align-items: center;
  gap: 10px;
  cursor: pointer;
  text-align: left;
}

.nav-item:hover {
  border-color: rgba(255, 255, 255, .10);
  background: rgba(255, 255, 255, .06);
  color: rgba(233, 233, 239, .92);
}

.nav-item.is-active {
  background: rgba(255, 255, 255, .07);
  border-color: rgba(255, 255, 255, .12);
  color: var(--text);
}

.nav-ico {
  width: 18px;
  height: 18px;
  display: grid;
  place-items: center;
  opacity: .92
}

.nav-item:hover .nav-ico {
  opacity: 1
}

.nav-ico svg {
  width: 18px;
  height: 18px
}

.nav-text {
  font-weight: 600;
  font-size: 14px
}

.main {
  position: absolute;
  left: var(--side-w);
  top: 0;
  right: 0;
  bottom: 0;
  padding: 18px;
}

.topbar {
  height: var(--top-h);
  display: flex;
  align-items: flex-start;
  justify-content: space-between;
  padding: 6px 6px 0 12px;
  position: relative;
  --grid-gap: 12px;
  --grid-cols: 4;
  --card-w: calc((100% - (var(--grid-gap) * (var(--grid-cols) - 1))) / var(--grid-cols));
  -webkit-app-region: drag;
}

.search,
.top-actions,
.icon-btn {
  -webkit-app-region: no-drag;
}


.search {
  width: var(--card-w);
  height: 36px;
  border-radius: 6px;
  background: rgba(255, 255, 255, .06);
  border: 1px solid rgba(255, 255, 255, .09);
  box-shadow: 0 10px 22px rgba(0, 0, 0, .42), 0 0 0 1px rgba(178, 75, 243, .06) inset;
}

.search input {
  width: 100%;
  height: 100%;
  padding: 0 12px;
  border: 0;
  outline: 0;
  background: transparent;
  color: rgba(233, 233, 239, .90);
  font-size: 13px;
  line-height: 36px;
}

.search input::placeholder {
  color: rgba(233, 233, 239, .40)
}

.top-actions {
  display: flex;
  align-items: center;
  gap: 8px;
  position: absolute;
  right: 8px;
  top: 3px;
}

.icon-btn {
  width: 26px;
  height: 26px;
  padding: 0;
  background: transparent;
  border: 0;
  color: rgba(233, 233, 239, .75);
  cursor: pointer;
  display: grid;
  place-items: center;
  opacity: .88;
}

.icon-btn:hover {
  color: rgba(233, 233, 239, .95);
  transform: translateY(-1px);
  opacity: 1
}

.icon-btn svg {
  width: 24px;
  height: 24px;
  opacity: .92
}

.icon-btn:hover svg {
  opacity: 1
}

.icon-btn.is-danger {
  color: rgba(233, 233, 239, .62)
}

.icon-btn.is-danger:hover {
  color: rgba(255, 120, 120, .92)
}

.panel {
  display: none;
  height: calc(100% - var(--top-h));
  opacity: 0;
  transform: translateY(6px);
  transition: opacity .18s ease, transform .18s ease;
}

.panel.is-active {
  display: block;
  opacity: 1;
  transform: translateY(0);
}

.grid {
  height: 100%;
  padding: 12px;
  display: grid;
  grid-template-columns: repeat(4, 1fr) !important;
  gap: 12px;
  align-content: start;
  overflow: auto;
  overscroll-behavior: contain;
  scroll-behavior: smooth;
  -webkit-overflow-scrolling: touch;
  -ms-overflow-style: none;
  scrollbar-width: none;
}

.grid::-webkit-scrollbar {
  width: 0;
  height: 0
}

.empty {
  color: rgba(233, 233, 239, .45);
  font-size: 13px;
  padding: 22px 8px;
}

/* ============================================
   CARDS - ULTRA AGGRESSIVE OVERRIDE
   ============================================ */

/* Base card style */
.grid .card {
  appearance: none !important;
  -webkit-appearance: none !important;
  border-radius: 20px !important;
  box-shadow: 0 10px 30px rgba(0, 0, 0, .4) !important;
  color: var(--text) !important;
  padding: 0 !important;
  text-align: left !important;
  cursor: pointer !important;
  overflow: visible !important;
  outline: none !important;
  position: relative !important;
  min-height: 154px !important;
  background: rgba(18, 16, 26, .7) !important;
  border: 1px solid rgba(255, 255, 255, .05) !important;
}

/* ALL WEAPON CARDS - Glassmorphism Elite Theme */
.grid .card.tier-default,
.grid .card.tier-common,
.grid .card.tier-uncommon,
.grid .card.tier-rare,
.grid .card.tier-epic,
.grid .card.tier-mythic,
.grid .replaceable-card,
.grid .category-card {
  backdrop-filter: blur(12px) !important;
  -webkit-backdrop-filter: blur(12px) !important;
  border: 1px solid rgba(255, 255, 255, 0.08) !important;
  box-shadow: 0 8px 32px 0 rgba(0, 0, 0, 0.6) !important;
}

/* Nameless (tier-default) */
.grid .card.tier-default {
  background: linear-gradient(135deg, rgba(212, 175, 55, 0.45), rgba(0, 0, 0, 0.4)) !important;
  border-color: rgba(212, 175, 55, 0.6) !important;
  box-shadow: 0 0 25px rgba(212, 175, 55, 0.2), 0 10px 40px rgba(0, 0, 0, .65) !important;
}

.grid .card.tier-common {
  background: linear-gradient(135deg, rgba(142, 142, 142, 0.25), rgba(0, 0, 0, 0.35)) !important;
}

.grid .card.tier-uncommon {
  background: linear-gradient(135deg, rgba(93, 138, 168, 0.3), rgba(0, 0, 0, 0.35)) !important;
}

.grid .card.tier-rare {
  background: linear-gradient(135deg, rgba(76, 110, 245, 0.25), rgba(0, 0, 0, 0.35)) !important;
}

.grid .card.tier-epic {
  background: linear-gradient(135deg, rgba(190, 75, 219, 0.3), rgba(0, 0, 0, 0.35)) !important;
}

.grid .card.tier-mythic {
  background: linear-gradient(135deg, rgba(250, 82, 82, 0.35), rgba(0, 0, 0, 0.35)) !important;
}

.grid .card.tier-legendary {
  background: linear-gradient(135deg, rgba(230, 80, 180, 0.35), rgba(0, 0, 0, 0.4)) !important;
}

.grid .card.tier-arcane {
  background: linear-gradient(135deg, rgba(210, 45, 50, 0.4), rgba(0, 0, 0, 0.45)) !important;
}



/* Replaceable & Category fallback to the requested slate-grey */
.grid .replaceable-card,
.grid .category-card {
  background: rgba(88, 99, 103, 0.5) !important;
}

/* Category cards: match tier-common */
.grid .category-card.category-tier {
  background: linear-gradient(135deg, rgba(88, 99, 103, 0.25), rgba(0, 0, 0, 0.35)) !important;
  border-color: rgba(255, 255, 25)__UTOPIA__");
        out.append(R"__UTOPIA__(5, 0.10) !important;
  box-shadow: 0 8px 32px rgba(0, 0, 0, .42), 0 0 0 1px rgba(255, 255, 255, 0.04) inset !important;
}

.grid .category-card.category-tier .card-notch {
  background: rgba(106, 116, 118, 0.95) !important;
  box-shadow: 0 0 12px rgba(106, 116, 118, 0.25);
}


/* Active state - enhanced glow without changing background color */
.grid .card.tier-default.is-active,
.grid .card.tier-common.is-active,
.grid .card.tier-uncommon.is-active,
.grid .card.tier-rare.is-active,
.grid .card.tier-epic.is-active,
.grid .card.tier-mythic.is-active,
.grid .card.tier-legendary.is-active,
.grid .card.tier-arcane.is-active,
.grid .replaceable-card.is-active,
.grid .category-card.is-active {
  border: 1px solid rgba(255, 255, 255, 0.4) !important;
  box-shadow: 0 0 30px rgba(0, 163, 255, 0.6), 0 8px 32px rgba(0, 0, 0, .8) !important;
  transform: translateY(-2px);
}

/* Keep nameless (tier-default) golden even when active */
.grid .card.tier-default.is-active,
.grid .replaceable-card.tier-default.is-active {
  border-color: rgba(212, 175, 55, 0.90) !important;
  box-shadow: 0 0 35px rgba(212, 175, 55, 0.5), 0 14px 34px rgba(0, 0, 0, .70) !important;
}


/* THE MODERN NOTCH (Solid Pill Style) */
.grid .card.tier-default .card-notch,
.grid .card.tier-common .card-notch,
.grid .card.tier-uncommon .card-notch,
.grid .card.tier-rare .card-notch,
.grid .card.tier-epic .card-notch,
.grid .card.tier-mythic .card-notch,
.grid .card.tier-legendary .card-notch,
.grid .card.tier-arcane .card-notch,
.grid .replaceable-card .card-notch,
.grid .category-card .card-notch {
  display: block !important;
  visibility: visible !important;
  opacity: 1 !important;
  position: absolute !important;
  left: 50% !important;
  top: 0 !important;
  transform: translateX(-50%) !important;
  width: 90px !important;
  height: 3px !important;
  background: rgba(255, 255, 255, 0.9) !important;
  /* Default white */
  border-bottom-left-radius: 4px !important;
  border-bottom-right-radius: 4px !important;
  z-index: 10000 !important;
  pointer-events: none !important;
  box-shadow: 0 1px 4px rgba(0, 0, 0, 0.3);
}

/* Individual Notch Colors by Rarity */
.grid .card.tier-default .card-notch {
  background: #d4af37 !important;
  height: 4px !important;
  box-shadow: 0 0 26px rgba(212, 175, 55, 0.95) !important;
}

.grid .card.tier-common .card-notch {
  background: rgba(106, 116, 118, 0.95) !important;
  box-shadow: 0 0 10px rgba(106, 116, 118, 0.35);
}

.grid .card.tier-uncommon .card-notch {
  background: rgba(62, 103, 136, 0.95) !important;
  box-shadow: 0 0 10px rgba(62, 103, 136, 0.40);
}

.grid .card.tier-rare .card-notch {
  background: rgba(58, 70, 123, 0.95) !important;
  box-shadow: 0 0 10px rgba(58, 70, 123, 0.40);
}

.grid .card.tier-epic .card-notch {
  background: rgba(105, 44, 143, 0.95) !important;
  box-shadow: 0 0 10px rgba(105, 44, 143, 0.40);
}

.grid .card.tier-mythic .card-notch {
  background: rgba(255, 64, 64, 0.9) !important;
  box-shadow: 0 0 10px rgba(255, 64, 64, 0.4);
}

.grid .card.tier-legendary .card-notch {
  background: rgba(200, 50, 160, 0.95) !important;
  box-shadow: 0 0 10px rgba(200, 50, 160, 0.45);
}

.grid .card.tier-arcane .card-notch {
  background: rgba(180, 40, 45, 0.95) !important;
  box-shadow: 0 0 12px rgba(180, 40, 45, 0.55);
}


/* Action cards - Matching Glass */
.grid .action-card:not(.replaceable-card):not(.category-card) {
  background: rgba(255, 255, 255, 0.03) !important;
  backdrop-filter: blur(10px) !important;
  border: 1px solid rgba(255, 255, 255, 0.05) !important;
}

.grid .action-card:not(.replaceable-card):not(.category-card) .card-notch {
  display: none !important;
  visibility: hidden !important;
}

/* USP | FIEND - Specific styling if needed, but rarity class handles it usually */


/* Specific skin overrides removed, handled by rarity classes now */


.grid .thumb-icon {
  display: flex;
  align-items: center;
  justify-content: center;
  width: 100%;
  height: 100%;
}

.grid .action-card .thumb-icon svg {
  width: 28px;
  height: 28px;
  opacity: .5;
}

/* Rarity based colors for Notch and Glows */
.grid .tier-default {
  --rarity-color: rgba(212, 175, 55, .55);
  --rarity-glow: rgba(212, 175, 55, .18);
}

.grid .tier-common {
  --rarity-color: rgba(106, 116, 118, .55);
  --rarity-glow: rgba(106, 116, 118, .18);
}

.grid .tier-uncommon {
  --rarity-color: rgba(62, 103, 136, .62);
  --rarity-glow: rgba(62, 103, 136, .20);
}

.grid .tier-rare {
  --rarity-color: rgba(58, 70, 123, .68);
  --rarity-glow: rgba(58, 70, 123, .22);
}

.grid .tier-epic {
  --rarity-color: rgba(105, 44, 143, .72);
  --rarity-glow: rgba(105, 44, 143, .26);
}

.grid .tier-mythic {
  --rarity-color: rgba(255, 64, 64, .95);
  --rarity-glow: rgba(255, 64, 64, .4);
}

.grid .tier-legendary {
  --rarity-color: rgba(200, 50, 160, .78);
  --rarity-glow: rgba(200, 50, 160, .28);
}

.grid .tier-arcane {
  --rarity-color: rgba(180, 40, 45, .82);
  --rarity-glow: rgba(180, 40, 45, .30);
}


/* Clean look, no strips or glows */
.grid .card::after {
  display: none;
}

.grid .card-inner {
  height: 100%;
  display: flex;
  flex-direction: column;
  justify-content: flex-start;
  padding: 24px 10px 10px;
  overflow: hidden;
  border-radius: 20px;
}

.grid .card-text {
  margin-top: auto;
  margin-bottom: 4px;
  text-align: left;
  padding-left: 8px;
  z-index: 10;
}

.grid .card-art {
  flex: 1;
  display: flex;
  align-items: center;
  justify-content: center;
  overflow: visible;
  padding-bottom: 5px;
}

.grid .card-img {
  max-width: 156px;
  max-height: 88px;
  width: auto;
  height: auto;
  object-fit: contain;
  filter: drop-shadow(0 10px 8px rgba(0, 0, 0, 1));
}

.grid .card-img-fallback {
  width: 100px;
  height: 50px;
  border-radius: 10px;
  background: linear-gradient(135deg, rgba(255, 45, 85, .1), rgba(178, 75, 243, .1));
  border: 1px solid rgba(255, 255, 255, .04);
}

.grid .card-weapon {
  font-family: "UtopiaBrand", sans-serif;
  font-size: 11px;
  font-weight: 500;
  color: rgba(233, 233, 239, .3);
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
  margin-bottom: 2px;
  text-transform: uppercase;
}

.grid .card-skin {
  font-family: "UtopiaBrand", sans-serif;
  font-size: 14px;
  font-weight: 800;
  color: #fff;
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
}

/* Action Cards should match Regular Cards in height */
/* Action card style already handled above for specificity */

.grid .action-card.is-active {
  background: rgba(255, 255, 255, .06) !important;
  box-shadow: 0 0 0 1px #6a7476, 0 8px 24px rgba(0, 0, 0, .5);
}

.grid .card:hover {
  transform: translateY(-4px);
  box-shadow: 0 20px 40px rgba(0, 0, 0, .70), 0 0 20px var(--rarity-color, rgba(255, 255, 255, .10));
}

.grid .card:active {
  transform: scale(.98)
}

/* Presets/Configs */
.configs {
  height: 100%;
  padding: 16px 18px 16px 22px;
  display: flex;
  flex-direction: column
}

.configs-head {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 2px 2px 10px
}

.configs-actions {
  display: flex;
  align-items: center;
  gap: 8px;
}

.cfg-head-btn {
  display: inline-flex;
  align-items: center;
  gap: 8px;
  height: 28px;
  padding: 0 12px;
  min-width: 96px;
  border-radius: 10px;
  border: 1px solid rgba(255, 255, 255, .14);
  background: rgba(255, 255, 255, .06);
  color: rgba(233, 233, 239, .92);
  font-family: inherit;
  font-size: 12px;
  font-weight: 700;
  letter-spacing: .2px;
}

.cfg-head-btn.is-primary {
  border-color: rgba(255, 255, 255, .14);
  background: rgba(255, 255, 255, .06);
  box-shadow: none;
  color: rgba(233, 233, 239, .92)
}

.cfg-head-btn.is-primary:hover {
  background: rgba(255, 255, 255, .08);
  box-shadow: none
}

.cfg-head-btn.is-secondary {
  border-color: rgba(255, 255, 255, .14);
  background: rgba(255, 255, 255, .06)
}

.cfg-head-btn:hover {
  background: rgba(255, 255, 255, .08)
}

.cfg-head-ico {
  width: 16px;
  height: 16px;
  display: grid;
  place-items: c)__UTOPIA__");
        out.append(R"__UTOPIA__(enter;
  opacity: .9;
}

.cfg-head-ico svg {
  width: 16px;
  height: 16px;
}

.cfg-ico-btn {
  width: auto;
  height: auto;
  border-radius: 10px;
  border: 0;
  background: transparent;
  color: rgba(233, 233, 239, .72);
  cursor: pointer;
  padding: 4px;
  display: grid;
  place-items: center;
  flex: 0 0 auto;
}

.cfg-ico-btn:hover {
  background: rgba(255, 255, 255, .06);
  color: rgba(233, 233, 239, .95);
}

.cfg-ico-btn svg {
  width: 15px;
  height: 15px;
}

.cfg-name {
  display: flex;
  align-items: center;
  gap: 8px;
}

.configs-title {
  font-weight: 700;
  font-size: 15px;
  padding-left: 4px;
  color: rgba(255, 255, 255, .92)
}

.configs-list {
  overflow: auto;
  padding-right: 2px;
  padding-left: 6px;
  overscroll-behavior: contain;
  scroll-behavior: smooth;
  -webkit-overflow-scrolling: touch;
  -ms-overflow-style: none;
  scrollbar-width: none
}

.configs-list::-webkit-scrollbar {
  width: 0;
  height: 0
}

.config-row {
  display: flex;
  align-items: center;
  gap: 14px;
  padding: 12px 12px;
  margin-bottom: 10px;
  border: 1px solid rgba(255, 255, 255, .08);
  background: rgba(255, 255, 255, .03);
  border-radius: 14px;
  box-shadow: 0 10px 26px rgba(0, 0, 0, .34);
  cursor: pointer
}

.config-row:hover {
  background: rgba(255, 255, 255, .05);
  border-color: rgba(255, 255, 255, .12);
  box-shadow: 0 14px 34px rgba(0, 0, 0, .42)
}

.config-row.is-selected {
  background: rgba(255, 255, 255, .06);
  border-color: rgba(255, 255, 255, .14)
}

.cfg-more {
  width: auto;
  height: auto;
  border-radius: 10px;
  border: 0;
  background: transparent;
  color: rgba(233, 233, 239, .72);
  cursor: pointer;
  padding: 4px;
  line-height: 24px;
  font-weight: 800
}

.cfg-more:hover {
  background: rgba(255, 255, 255, .06);
  color: rgba(233, 233, 239, .95)
}

.cfg-main {
  flex: 1;
  min-width: 0
}

.cfg-name {
  font-family: "UtopiaBrand", "Montserrat", ui-sans-serif, system-ui, Arial, sans-serif;
  font-weight: 800;
  font-size: 14px;
  color: rgba(255, 255, 255, .92);
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis
}

.cfg-meta {
  margin-top: 4px;
  font-size: 10.5px;
  color: rgba(233, 233, 239, .45);
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis
}

.cfg-actions {
  flex: 0 0 auto;
  display: inline-flex;
  align-items: center;
  gap: 8px;
}

.cfg-btn {
  height: 28px;
  min-width: 86px;
  padding: 0 14px;
  border-radius: 10px;
  border: 1px solid rgba(255, 255, 255, .10);
  background: rgba(255, 255, 255, .06);
  color: rgba(255, 255, 255, .95);
  font-weight: 800;
  cursor: pointer
}

.cfg-btn:hover {
  background: rgba(255, 255, 255, .08);
  box-shadow: 0 0 0 1px rgba(178, 75, 243, .18)
}

.cfg-btn.is-loaded {
  border-color: rgba(255, 255, 255, .12);
  background: rgba(255, 255, 255, .06);
  color: rgba(233, 233, 239, .72);
}

.cfg-btn:disabled {
  cursor: not-allowed;
  opacity: .95;
  filter: none
}

#renamePresetModal .btn,
#createPresetModal .btn,
#deletePresetModal .btn {
  height: 36px;
  padding: 0 18px;
  border-radius: 12px;
  font-weight: 700
}

#renamePresetModal .btn-primary,
#createPresetModal .btn-primary,
#deletePresetModal .btn-primary {
  background: rgba(255, 255, 255, .06);
  border: 1px solid rgba(255, 255, 255, .14);
  box-shadow: none;
  color: rgba(233, 233, 239, .92);
  transform: none
}

#renamePresetModal .btn-primary:hover,
#createPresetModal .btn-primary:hover,
#deletePresetModal .btn-primary:hover {
  filter: none;
  background: rgba(255, 255, 255, .08);
  transform: none
}

.btn {
  height: 28px;
  padding: 0 12px;
  border-radius: 10px;
  border: 1px solid rgba(255, 255, 255, .14);
  background: rgba(255, 255, 255, .06);
  color: rgba(233, 233, 239, .90);
  cursor: pointer;
}

.btn:hover {
  background: rgba(255, 255, 255, .08)
}

/* Modal (used by index.html) */
.modal-overlay {
  position: fixed;
  top: 0;
  left: 0;
  right: 0;
  bottom: 0;
  background: rgba(0, 0, 0, .75);
  backdrop-filter: blur(8px);
  z-index: 1000;
  display: none;
  align-items: center;
  justify-content: center;
  padding: 20px;
}

.modal {
  width: 100%;
  max-width: 480px;
  background: #0e0b18;
  border: 1px solid rgba(255, 255, 255, .10);
  border-radius: 20px;
  box-shadow: 0 24px 64px rgba(0, 0, 0, .80);
  display: flex;
  flex-direction: column;
  overflow: hidden;
}

.modal-head {
  padding: 16px 20px;
  border-bottom: 1px solid rgba(255, 255, 255, .06);
  display: flex;
  align-items: center;
  justify-content: space-between;
  background: rgba(255, 255, 255, .02)
}

.modal-title {
  font-weight: 700;
  font-size: 16px;
  letter-spacing: .5px
}

.modal-body {
  padding: 20px;
  display: flex;
  flex-direction: column;
  gap: 16px;
  max-height: 70vh;
  overflow: auto
}

.modal-foot {
  padding: 16px 20px;
  border-top: 1px solid rgba(255, 255, 255, .06);
  display: flex;
  justify-content: flex-end;
  gap: 10px;
  background: rgba(255, 255, 255, .02)
}

.form-group {
  display: flex;
  flex-direction: column;
  gap: 8px
}

.form-group label {
  font-size: 12px;
  color: var(--muted);
  font-weight: 600;
  margin-left: 2px
}

.form-group input,
.form-group select {
  height: 40px;
  background: rgba(0, 0, 0, .30);
  border: 1px solid rgba(255, 255, 255, .10);
  border-radius: 10px;
  padding: 0 12px;
  color: var(--text);
  font-family: inherit;
  font-size: 14px;
  outline: none
}

.form-group input:focus,
.form-group select:focus {
  border-color: var(--accent2);
  background: rgba(0, 0, 0, .50)
}

.btn-primary {
  background: linear-gradient(135deg, var(--accent1), var(--accent2));
  border: 0;
  color: #fff;
  font-weight: 700;
  padding: 0 20px;
  height: 36px;
  box-shadow: 0 4px 12px rgba(178, 75, 243, .30)
}

.btn-primary:hover {
  filter: brightness(1.06);
  transform: translateY(-1px)
}

.btn-primary:active {
  transform: translateY(0)
}

.notch {
  position: fixed;
  top: 0;
  left: 50%;
  transform: translateX(-50%);
  width: 140px;
  height: 24px;
  background: var(--side);
  border-bottom-left-radius: 14px;
  border-bottom-right-radius: 14px;
  z-index: 9999;
  border: 1px solid rgba(255, 255, 255, .05);
  border-top: 0;
}

@media (max-width: 1100px) {
  :root {
    --side-w: 190px
  }

  .grid {
    grid-template-columns: repeat(4, 1fr) !important
  }
}

@media (max-width: 860px) {
  .grid {
    grid-template-columns: repeat(3, 1fr) !important
  }
}

.splash {
  position: fixed;
  top: 0;
  left: 0;
  width: 100%;
  height: 100%;
  background:
    radial-gradient(1400px 1000px at 80% 10%, rgba(120, 60, 180, .15), rgba(0, 0, 0, 0) 60%),
    radial-gradient(1100px 800px at 20% 92%, rgba(180, 80, 120, .12), rgba(0, 0, 0, 0) 65%),
    radial-gradient(800px 600px at 50% 50%, rgba(150, 50, 80, .06), rgba(0, 0, 0, 0) 70%),
    linear-gradient(180deg, rgba(9, 9, 14, 0.95) 0%, rgba(15, 15, 22, 0.9) 50%, rgba(13, 13, 20, 0.95) 100%);
  backdrop-filter: blur(15px);
  -webkit-backdrop-filter: blur(15px);
  display: flex;
  align-items: center;
  justify-content: center;
  z-index: 10000;
  opacity: 1;
  transition: opacity 0.8s cubic-bezier(0.4, 0, 0.2, 1);
}

.splash.is-hidden {
  opacity: 0;
  pointer-events: none;
}

.splash-inner {
  text-align: center;
  animation: splashFloat 3s ease-in-out infinite;
  position: relative;
}

.splash-brand {
  font-family: "UtopiaBrand", "Montserrat", "SF Pro Display", "SF Pro Text", -apple-system, BlinkMacSystemFont, "Segoe UI", "Manrope", ui-sans-serif, system-ui, Arial, sans-serif;
  font-weight: 900;
  letter-spacing: 6.4px;
  font-size: 56px;
  line-height: 60px;
  margin-bottom: 32px;
  color: rgba(255, 255, 255, .98);
  text-shadow: 
    0 8px 32px rgba(0, 0, 0, .9),
    0 0 60px rgba(120, 60, 180, .3),
    0 0 90px rgba(180, 80, 120, .2),
    0 4px 8px rgba(150, 50, 80, .3);
  background: linear-gradient(135deg, #ffffff 0%, #b84fb3 50%, #783cb4 100%);
  -webkit-background-clip: text;
  -webkit-text-fill-color: transparent;
  background-clip: text;
  animation: shimmer 3s ease-in-out infinite;
}

.splash-loader {
  width: 80px;
  height: 80px;
  margin: 0 auto;
  position: relative;
  border: 4px solid rgba(255, 255, 255, .08);
  border-radius: 50%;
  background: 
    radial-gradient(circle at 30% 30%, rgba(180, 80, 120, .12), transparent 40%),
    radial-gradient(circle at 70% 70%, rgba(120, 60, 180, .08), transparent 40%);
  backdrop-filter: blur(10px);
  -webkit-backdrop-filter: blur(10px);
}

.splash-loader::before {
  content: '';
  position: absolute;
  top: -4px;
  left: -4px;
  right: -4px;
  bottom: -4px;
  border: 4px solid transparent;
  border-top: 4px solid #b84fb3;
  border-radius: 50%;
  animation: spin 1.2s cubic-bezier(0.4, 0, 0.2, 1) infinite;
  box-shadow: 
    0 0 20px rgba(184, 79, 179, .5),
    inset 0 0 20px rgba(184, 79, 179, .15);
}

.splash-loader::after {
  content: '';
  position: absolute;
  top: 8px;
  left: 8px;
  right: 8px;
  bottom: 8px;
  border: 2px solid transparent;
  border-bottom: 2px solid #783cb4;
  border-radius: 50%;
  animation: spinReverse 0.8s cubic-bezier(0.4, 0, 0.2, 1) infinite;
  opacity: 0.6;
}

@keyframes splashFloat {
  0%, 100% {
    transform: translateY(0px) scale(1);
  }
  50% {
    transform: translateY(-10px) scale(1.02);
  }
}

@keyframes shimmer {
  0%, 100% {
    background-position: 0% 50%;
  }
  50% {
    background-position: 100% 50%;
  }
}

@keyframes spin {
  0% { transform: rotate(0deg); }
  100% { transform: rotate(360deg); }
}

@keyframes spinReverse {
  0% { transform: rotate(360deg); }
  100% { transform: rotate(0deg); }
}

@media (max-width: 560px) {
  .grid {
    grid-template-columns: repeat(2, 1fr) !important
  }
  
  .splash-brand {
    font-size: 36px;
    letter-spacing: 3.6px;
    line-height: 40px;
    margin-bottom: 24px;
  }
  
  .splash-loader {
    width: 60px;
    height: 60px;
  }
  
  .splash {
    backdrop-filter: blur(10px);
    -webkit-backdrop-filter: blur(10px);
  }
}

@media (max-width: 360px) {
  .splash-brand {
    font-size: 28px;
    letter-spacing: 2.8px;
    line-height: 32px;
  }
  
  .splash-loader {
    width: 50px;
    height: 50px;
  }
})__UTOPIA__");
        return out;
    }();
    return k;
}

inline const std::string& GetEmbeddedScriptJs()
{
    static const std::string k = [] {
        std::string out;
        out.reserve(132698);
        out.append(R"__UTOPIA__(
const __UTOPIA_DEBUG__ = false;
if (!__UTOPIA_DEBUG__) {
  try { console.log = function () {}; } catch (e) { }
}

const __utopiaSmoothScrollState = new WeakMap();
function enableSmoothWheelScroll(el) {
  try {
    if (!el || !(el instanceof Element)) return;
    if (__utopiaSmoothScrollState.has(el)) return;

    if (el.scrollHeight <= el.clientHeight) {
      return;
    }

    const state = {
      target: el.scrollTop,
      animId: 0,
      lastTs: 0
    };
    __utopiaSmoothScrollState.set(el, state);

    const clamp = (v, lo, hi) => Math.max(lo, Math.min(hi, v));

    const step = (ts) => {
      try {
        const s = __utopiaSmoothScrollState.get(el);
        if (!s) return;

        const dt = s.lastTs ? (ts - s.lastTs) : 16;
        s.lastTs = ts;

        const current = el.scrollTop;
        const maxScroll = Math.max(0, el.scrollHeight - el.clientHeight);
        s.target = clamp(s.target, 0, maxScroll);

        const diff = s.target - current;
        const k = 1 - Math.pow(0.08, dt / 16);
        const next = current + diff * k;
        el.scrollTop = next;

        if (Math.abs(diff) > 0.5) {
          s.animId = requestAnimationFrame(step);
        } else {
          el.scrollTop = s.target;
          s.animId = 0;
          s.lastTs = 0;
        }
      } catch (e) {
        const s = __utopiaSmoothScrollState.get(el);
        if (s) {
          s.animId = 0;
        }
      }
    };

    el.addEventListener('wheel', (e) => {
      try {
        if (e.ctrlKey) return;

        if (el.scrollHeight <= el.clientHeight) return;

        if (Math.abs(e.deltaX) > Math.abs(e.deltaY)) return;

        const s = __utopiaSmoothScrollState.get(el);
        if (!s) return;

        const maxScroll = Math.max(0, el.scrollHeight - el.clientHeight);
        const delta = e.deltaY;
        if (!Number.isFinite(delta) || delta === 0) return;

        s.target = clamp((s.animId ? s.target : el.scrollTop) + delta, 0, maxScroll);
        e.preventDefault();
        if (!s.animId) s.animId = requestAnimationFrame(step);
      } catch (e) {
      }
    }, { passive: false });
  } catch (e) {
  }
}

const __UTOPIA_TRANSPARENT_GIF__ = 'data:image/gif;base64,R0lGODlhAQABAIAAAAAAAP///ywAAAAAAQABAAACAUwAOw==';

let __utopiaImgObserver = null;
function setupLazyImages() {
  try {
    if (!('IntersectionObserver' in window)) {
      document.querySelectorAll('img.lazy-img[data-src]').forEach((img) => {
        if (!img.getAttribute('src')) img.setAttribute('src', img.getAttribute('data-src'));
        img.removeAttribute('data-src');
        img.classList.remove('lazy-img');
      });
      return;
    }

    if (!__utopiaImgObserver) {
      __utopiaImgObserver = new IntersectionObserver((entries) => {
        for (const e of entries) {
          if (!e.isIntersecting) continue;
          const img = e.target;
          const ds = img.getAttribute('data-src');
          if (ds) {
            img.setAttribute('src', ds);
            img.removeAttribute('data-src');
          }
          img.classList.remove('lazy-img');
          __utopiaImgObserver.unobserve(img);
        }
      }, { root: null, rootMargin: '500px 0px', threshold: 0.01 });
    }

    document.querySelectorAll('img.lazy-img[data-src]').forEach((img) => {
      __utopiaImgObserver.observe(img);
    });
  } catch (e) { }
}

const DEFAULT_WEAPONS = [
  { id: "m40_cursedfire", name: "M40 | Cursed Fire", signature: "29 C7 00 00", imagePath: "", rarity: "Legendary" },
  { id: "sm1014_blaster", name: "SM1014 | Blaster", signature: "A6 AF 00 00", imagePath: "", rarity: "Legendary" },
  { id: "usp_fiend", name: "USP | Fiend", signature: "B4 2E 00 00", imagePath: "", rarity: "Uncommon" },
  { id: "m60_turret", name: "M60 | Turret", signature: "96 B9 00 00", imagePath: "", rarity: "Legendary" },
  { id: "sm1014_bolt", name: "SM1014 | Bolt", signature: "E6 AF 00 00", imagePath: "", rarity: "Legendary" },
  { id: "m40_impale", name: "M40 | Impale", signature: "19 C7 00 00", imagePath: "", rarity: "Legendary" },
  { id: "p90_jungle", name: "P90 | Jungle", signature: "EE A9 00 00", imagePath: "", rarity: "Legendary" },
  { id: "g22_scale", name: "G22 | Scale", signature: "B9 2A 00 00", imagePath: "", rarity: "Legendary" },
  { id: "fnfal_acidcarbon", name: "FN FAL | Acid Carbon", signature: "E9 B7 00 00", imagePath: "", rarity: "Common" },
  { id: "deagle_glory", name: "Deagle | Glory", signature: "58 24 00 00", imagePath: "", rarity: "Legendary" },
  { id: "p90_coldlead", name: "P90 | Cold Lead", signature: "A1 B3 00 00", imagePath: "", rarity: "Common" },
  { id: "fabm_vein", name: "FabM | Vein", signature: "69 C9 00 00", imagePath: "", rarity: "Legendary" },
];

const DEFAULT_CATEGORIES = [
  "Knifes", "Gloves", "G22", "USP", "Berettas", "P350", "TEC9", "Five-Seven", "Deagle",
  "Fabm", "SM1014", "SPAS", "M60", "MAC10", "UMP45", "MP5", "MP7", "Akimbo Uzi",
  "P90", "FNFAL", "FAMAS", "VAL", "M4", "M4A1", "AKR", "AKR12", "M16", "M40",
  "Mallard", "M110", "AWM"
];

const state = {
  tab: 'inventory',
  query: '',
  skins: [],
  skinsRaw: null,
  inventorySkins: [],
  categories: DEFAULT_CATEGORIES,

  replaceableWeapons: DEFAULT_WEAPONS,
  currentCategory: null,
  sourceWeaponSig: null,
  selectedAddress: null, 
  view: 'main',
  isScanning: false, 
  activeSkins: new Set(),
  configs: [],
  presets: [],
  presetSteps: [],
  selectedConfigId: null,
  loadedPresetId: null,
  renamePresetId: null,
  deletePresetId: null,
  scrollPositions: {} 
};

const PRESETS_STORAGE_KEY = 'utopia_presets_v1';

function loadPresets() {
  try {
    const raw = localStorage.getItem(PRESETS_STORAGE_KEY);
    const parsed = raw ? JSON.parse(raw) : [];
    if (Array.isArray(parsed)) {
      state.presets = parsed;
    } else {
      state.presets = Array.isArray(parsed?.presets) ? parsed.presets : [];
      state.loadedPresetId = parsed?.loadedPresetId ? String(parsed.loadedPresetId) : null;
    }
  } catch (e) {
    state.presets = [];
  }
}

async function exportPreset(preset) {
  try {
    const data = JSON.stringify(preset, null, 2);
    const safeName = String(preset?.name || 'preset').replace(/[^a-z0-9_\- ]/gi, '_');
    const filename = `${safeName}.json`;

   
    if (typeof window.showSaveFilePicker === 'function') {
      const handle = await window.showSaveFilePicker({
        suggestedName: filename,
        types: [
          {
            description: 'JSON',
            accept: {
              'application/json': ['.json']
            }
          }
        ]
      });

      const writable = await handle.createWritable();
      await writable.write(data);
      await writable.close();
      showNotification('Exported', 'success');
      return;
    }

    const blob = new Blob([data], { type: 'application/json' });
    const url = URL.createObjectURL(blob);
    const a = document.createElement('a');
    a.href = url;
    a.download = filename;
    document.body.appendChild(a);
    a.click();
    a.remove();
    URL.revokeObjectURL(url);
    showNotification('Exported', 'success');
  } catch (e) {
    const name = String(e?.name || '');
    if (name === 'AbortError') return;
    showNotification('Export failed', 'info');
  }
}

function importPresetObject(obj) {
  if (!obj || typeof obj !== 'object') return null;
  const steps = Array.isArray(obj.steps) ? obj.steps : [];
  if (!steps.length) return null;
  return {
    id: String(Date.now()),
    name: String(obj.name || `Preset ${state.presets.length + 1}`),
    createdDate: String(obj.creat)__UTOPIA__");
        out.append(R"__UTOPIA__(edDate || obj.modifiedDate || new Date().toISOString()),
    steps: steps.map((s) => ({
      category: String(s.category || ''),
      skinId: String(s.skinId || ''),
      skinName: String(s.skinName || ''),
      sourceSig: String(s.sourceSig || ''),
      address: (typeof s.address === 'number' && s.address > 0) ? s.address : 0
    }))
  };
}

function normalizeImportedPresets(obj) {
  try {
    if (!obj) return [];
    if (Array.isArray(obj)) return obj;
    if (Array.isArray(obj.presets)) return obj.presets;
    if (Array.isArray(obj.configs)) return obj.configs;
    if (obj && typeof obj === 'object') return [obj];
    return [];
  } catch {
    return [];
  }
}

function savePresets() {
  try {
    localStorage.setItem(PRESETS_STORAGE_KEY, JSON.stringify({
      presets: state.presets || [],
      loadedPresetId: state.loadedPresetId ? String(state.loadedPresetId) : null
    }));
  } catch (e) {
  }
}

function recordPresetStep(step) {
  try {
    if (!step) return;
    if (!step.sourceSig || !step.skinId || !step.category) return;
    state.presetSteps.push({
      ...step,
      at: Date.now()
    });
  } catch (e) {
  }
}

function sleep(ms) {
  return new Promise((r) => setTimeout(r, ms));
}

async function getInstancesOnce(signature, timeoutMs = 900) {
  const sig = String(signature || '').trim();
  if (!sig) return [];

  try {
    if (state._pendingInstancesResolve) {
      try { state._pendingInstancesResolve([]); } catch (e) { }
      state._pendingInstancesResolve = null;
    }

    const p = new Promise((resolve) => {
      state._pendingInstancesResolve = resolve;
    });

    sendNativeMessage(JSON.stringify({
      command: 'getInstances',
      signature: sig
    }));

    const t = new Promise((resolve) => setTimeout(() => resolve([]), timeoutMs));
    const list = await Promise.race([p, t]);
    return Array.isArray(list) ? list : [];
  } catch (e) {
    return [];
  } finally {
    state._pendingInstancesResolve = null;
  }
}

function parseFirstAddress(instances) {
  try {
    const arr = Array.isArray(instances) ? instances : [];
    if (!arr.length) return 0;
    const first = arr[0];
    const addr = (typeof first === 'number') ? first : Number(first?.address ?? first?.addr ?? first?.Address ?? 0);
    return addr > 0 ? addr : 0;
  } catch (e) {
    return 0;
  }
}

async function applyPreset(preset) {
  const steps = Array.isArray(preset?.steps) ? preset.steps : [];
  if (!steps.length) {
    showNotification('Preset is empty', 'info');
    return;
  }

  state.loadedPresetId = String(preset.id);
  savePresets();
  if (state.tab === 'configs') renderConfigs();

  showNotification(`Applying preset: ${preset.name}`, 'info');

  try {
    steps.forEach((s) => {
      if (s?.skinId) state.activeSkins.add(String(s.skinId));
    });
    if (state.tab === 'inventory') renderCards();
  } catch (e) { }

  for (const s of steps) {
    const category = String(s?.category || '').trim();
    const skinId = String(s?.skinId || '').trim();
    const sourceSig = String(s?.sourceSig || '').trim();
    if (!category || !skinId || !sourceSig) continue;

    let addr = (typeof s.address === 'number' && s.address > 0) ? s.address : 0;
    if (!addr) {
      const instances = await getInstancesOnce(sourceSig);
      addr = parseFirstAddress(instances);
    }

    sendNativeMessage(JSON.stringify({
      command: 'injectCategorizedSkin',
      category,
      skinId,
      sourceSig,
      address: addr
    }));

    await sleep(180);
  }

  showNotification(`Preset "${preset.name}" applied`, 'success');
  sendNativeMessage('getActiveSkins');
  sendNativeMessage('getSkins');
  if (state.tab === 'inventory') renderCards();
}


function getWikiImage(name) {
  if (!name) return '';
  const clean = name.replace(/\s*\|\s*/g, '_').replace(/\s+/g, '_');
  return `https://standoff-2.fandom.com/ru/wiki/Special:FilePath/${clean}.png`;
}

function getLocalIcon(name) {
  if (!name) return '';
  const map = {
    'AKR': '_________AKR.webp',
    'AKR12': '_________AKR12.webp',
    'AWM': '_________AWM.webp',
    'Akimbo Uzi': '_________Akimbo_Uzi.webp',
    'Berettas': '_________Berettas.webp',
    'Deagle': '_________Desert_Eagle.webp',
    'FAMAS': '_________FAMAS.webp',
    'FNFAL': '_________FN_FAL.webp',
    'Fabm': '_________FabM.webp',
    'Five-Seven': '_________Five-Seven.webp',
    'G22': '_________G22.webp',
    'Knifes': '_________Knife.webp',
    'M110': '_________M110.webp',
    'M16': '_________M16.webp',
    'M4': '_________M4.webp',
    'M40': '_________M40.webp',
    'M4A1': '_________M4A1.webp',
    'M60': '_________M60.webp',
    'MAC10': '_________MAC10.webp',
    'MP5': '_________MP5.webp',
    'MP7': '_________MP7.webp',
    'P350': '_________P350.webp',
    'P90': '_________P90.webp',
    'SM1014': '_________SM1014.webp',
    'SPAS': '_________SPAS.webp',
    'TEC9': '_________TEC-9.webp',
    'UMP45': '_________UMP45.webp',
    'USP': '_________USP.webp',
    'VAL': '_________VAL.webp'
  };

  const cleanName = name.replace(/#/g, '').replace(/\d+\s+/g, '').trim();
  if (map[cleanName]) return `skins/${map[cleanName]}`;

  const matches = Object.entries(map)
    .filter(([k]) => cleanName.includes(k))
    .sort((a, b) => b[0].length - a[0].length);

  return matches.length > 0 ? `skins/${matches[0][1]}` : '';
}



function sendNativeMessage(payload) {
  if (window.chrome && window.chrome.webview) {
    window.chrome.webview.postMessage(payload);
  }
}

function setTab(nextTab) {
  state.tab = nextTab;

  document.querySelectorAll('.nav-item').forEach((b) => {
    b.classList.toggle('is-active', b.dataset.tab === nextTab);
  });

  document.querySelectorAll('.panel').forEach((p) => {
    p.classList.toggle('is-active', p.dataset.panel === nextTab);
  });

  if (nextTab === 'inventory') {
    renderCards(); 
    requestSkins();
  } else {
    requestConfigs();
  }
}

const SKIN_DATABASE = {
  "G22": [
    { name: "G22 | Pixel Camouflage", signature: "F9 2A 00 00" }, { name: "G22 | Nest", signature: "FA 2A 00 00" }, { name: "G22 | Pattern", signature: "FD 2A 00 00" }, { name: "G22 | Inferno", signature: "FE 2A 00 00" },
    { name: "G22 | Frost Wyrm", signature: "00 2B 00 00" }, { name: "G22 | Relic", signature: "8D A0 00 00" },
    { name: "G22 | Starfall", signature: "8E A0 00 00" }, { name: "G22 | New 1", signature: "AD EE 00 00" },
    { name: "G22 | Monster", signature: "BF 15 01 00" }, { name: "G22 | White Carbon", signature: "C0 15 01 00" },
    { name: "G22 | Carbon", signature: "D3 3C 01 00" }, { name: "G22 | Yellow Line", signature: "D4 3C 01 00" },
    { name: "G22 | Casual", signature: "18 98 02 00" }, { name: "G22 | Steel Grip", signature: "55 34 03 00" },
    { name: "G22 | Lion Lord", signature: "73 82 03 00" }, { name: "G22 | Haunt", signature: "A7 A9 03 00" },
    { name: "G22 | Briar", signature: "43 AA 03 00" }, { name: "G22 | Impulse", signature: "4F AA 03 00" }
  ],
  "USP": [
    { name: "USP | Genesis", signature: "E1 2E 00 00" }, { name: "USP | 2 Years", signature: "E2 2E 00 00" },
    { name: "USP | 2 Years Red", signature: "E3 2E 00 00" }, { name: "USP | Fiend", signature: "F1 A0 00 00" },
    { name: "USP | Pisces", signature: "FC A0 00 00" },
    { name: "USP | New 1", signature: "11 EF 00 00" }, { name: "USP | Geometric", signature: "30 3D 01 00" },
    { name: "USP | Line", signature: "3E 3D 01 00" }, { name: "USP | Yellow", signature: "3F 3D 01 00" },
    { name: "USP | Chameleon", signature: "70 D9 01 00" }, { name: "USP | Stickerbomb", signature: "B0 75 02 00" },
    { name: "USP | Purple Camo", signature: "24 98 02 00" },
    { name: "USP | Digital Burst", signature: "4A 0D 03 00" }, { name: "USP | Sto)__UTOPIA__");
        out.append(R"__UTOPIA__(ne Cold", signature: "56 34 03 00" },
    { name: "USP | Ignite", signature: "69 5B 03 00" }, { name: "USP | Griffin", signature: "7A 82 03 00" },
    { name: "USP | Mirage Menace", signature: "99 A9 03 00" }, { name: "USP | Ghosts", signature: "DF A9 03 00" },
    { name: "USP | Suture", signature: "07 AA 03 00" }, { name: "USP | Rainforest", signature: "2D AA 03 00" },
    { name: "USP | Celestial Tiger", signature: "6E AA 03 00" }
  ],
  "AKR": [
    { name: "AKR | Treasure Hunter", signature: "E2 AB 00 00" }, { name: "AKR | Tiger", signature: "E3 AB 00 00" },
    { name: "AKR | Sport", signature: "E4 AB 00 00" }, { name: "AKR | Necromancer", signature: "E5 AB 00 00" },
    { name: "AKR | Carbon", signature: "E6 AB 00 00" }, { name: "AKR | 2 Years Red", signature: "E7 AB 00 00" },
    { name: "AKR | Worm", signature: "71 AD 00 00" }, { name: "AKR | Fabric Storm", signature: "81 D4 00 00" },
    { name: "AKR | Dragon", signature: "B2 49 01 00" }, { name: "AKR | Nano", signature: "B3 49 01 00" },
    { name: "AKR | Scale", signature: "F0 E5 01 00" }, { name: "AKR | Night Fury", signature: "10 34 02 00" },
    { name: "AKR | Tag King", signature: "11 98 02 00" }, { name: "AKR | Scylla", signature: "21 BF 02 00" },
    { name: "AKR | Digital Burst", signature: "49 0D 03 00" }, { name: "AKR | Steel Grip", signature: "54 34 03 00" },
    { name: "AKR | Evolution", signature: "6B 5B 03 00" }, { name: "AKR | Mirage Menace", signature: "9B A9 03 00" },
    { name: "AKR | Icewing", signature: "B3 A9 03 00" }, { name: "AKR | Vermilion", signature: "22 AA 03 00" },
    { name: "AKR | Genesis", signature: "45 AA 03 00" }, { name: "AKR | Orchid", signature: "69 AA 03 00" }
  ],
  "AKR12": [
    { name: "AKR12 | Railgun", signature: "C9 AF 00 00" }, { name: "AKR12 | Pixel Camouflage", signature: "CA AF 00 00" },
    { name: "AKR12 | Mechanic", signature: "CB AF 00 00" }, { name: "AKR12 | Aurora", signature: "CC AF 00 00" },
    { name: "AKR12 | Geometric", signature: "B0 49 01 00" }, { name: "AKR12 | Carbon", signature: "14 4A 01 00" },
    { name: "AKR12 | Spring", signature: "15 4A 01 00" }, { name: "AKR12 | Flow", signature: "C0 70 01 00" },
    { name: "AKR12 | 4 Years", signature: "D0 97 01 00" }, { name: "AKR12 | Roar", signature: "54 E6 01 00" },
    { name: "AKR12 | Armored", signature: "64 0D 02 00" }, { name: "AKR12 | Transistor", signature: "65 0D 02 00" },
    { name: "AKR12 | Steam Beast", signature: "12 98 02 00" }, { name: "AKR12 | Carving", signature: "30 BF 02 00" },
    { name: "AKR12 | Riot", signature: "31 E6 02 00" }, { name: "AKR12 | Ashbringer", signature: "71 82 03 00" },
    { name: "AKR12 | Haunt", signature: "AB A9 03 00" }, { name: "AKR12 | Cold Hearted", signature: "0C AA 03 00" },
    { name: "AKR12 | Hanami", signature: "16 AA 03 00" }, { name: "AKR12 | Emberbird", signature: "FF A9 03 00" },
    { name: "AKR12 | Shark", signature: "54 AA 03 00" }, { name: "AKR12 | Kensei", signature: "7A AA 03 00" },
    { name: "AKR12 | Mimicry", signature: "E4 A9 03 00" }
  ],
  "AWM": [
    { name: "AWM | Sport", signature: "39 C7 00 00" }, { name: "AWM | Phoenix", signature: "3A C7 00 00" },
    { name: "AWM | Gear", signature: "3B C7 00 00" }, { name: "AWM | Scratch", signature: "3C C7 00 00" },
    { name: "AWM | Sport V2", signature: "3E C7 00 00" }, { name: "AWM | Genesis", signature: "3F C7 00 00" },
    { name: "AWM | 2 Years Red", signature: "40 C7 00 00" }, { name: "AWM | Winter Sport", signature: "4D FE 00 00" },
    { name: "AWM | Treasure Hunter", signature: "70 4C 01 00" }, { name: "AWM | Dragon", signature: "87 4C 01 00" },
    { name: "AWM | Polar Night", signature: "7C 73 01 00" }, { name: "AWM | BOOM", signature: "AC E8 01 00" },
    { name: "AWM | Elevation", signature: "AD E8 01 00" }, { name: "AWM | Stickerbomb", signature: "EC 84 02 00" },
    { name: "AWM | Poseidon", signature: "22 BF 02 00" }, { name: "AWM | Kings", signature: "6C 5B 03 00" },
    { name: "AWM | Xenoguard", signature: "86 A9 03 00" }, { name: "AWM | Nebula", signature: "8D A9 03 00" },
    { name: "AWM | Festal Wrap", signature: "B5 A9 03 00" }, { name: "AWM | Hohei Taisho", signature: "E6 A9 03 00" },
    { name: "AWM | Spectral", signature: "FE A9 03 00" }, { name: "AWM | Sylvan", signature: "3E AA 03 00" },
    { name: "AWM | Ravage", signature: "5B AA 03 00" }, { name: "AWM | Moonstone", signature: "74 AA 03 00" },
    { name: "AWM | Cold Blooded", signature: "53 34 03 00" }
  ],
  "M4": [
    { name: "M4 | Lizard", signature: "39 AE 00 00" }, { name: "M4 | Samurai", signature: "3B AE 00 00" },
    { name: "M4 | Predator", signature: "B1 B3 00 00" }, { name: "M4 | Necromancer", signature: "B2 B3 00 00" },
    { name: "M4 | Tiger", signature: "B3 B3 00 00" }, { name: "M4 | Pro", signature: "B6 B3 00 00" },
    { name: "M4 | Grand Prix", signature: "B7 B3 00 00" }, { name: "M4 | Pixel Storm", signature: "49 D5 00 00" },
    { name: "M4 | Revival", signature: "78 4A 01 00" }, { name: "M4 | Night Wolf", signature: "90 4A 01 00" },
    { name: "M4 | Demon", signature: "B8 E6 01 00" }, { name: "M4 | R.O.N.I.N. mk56", signature: "C8 0D 02 00" },
    { name: "M4 | Minotaur", signature: "24 BF 02 00" }, { name: "M4 | Sunset", signature: "41 0D 03 00" },
    { name: "M4 | Powergame", signature: "68 5B 03 00" }, { name: "M4 | N-Kai", signature: "AC A9 03 00" },
    { name: "M4 | Flock", signature: "DB A9 03 00" }, { name: "M4 | Ironclad", signature: "FC A9 03 00" },
    { name: "M4 | Furious Sharpshooter", signature: "0D AA 03 00" }, { name: "M4 | Kachi", signature: "12 AA 03 00" },
    { name: "M4 | Flex", signature: "4C AA 03 00" }
  ],
  "M4A1": [
    { name: "M4A1 | Bubblegum", signature: "8C E5 01 00" }, { name: "M4A1 | Kitsune", signature: "8D E5 01 00" },
    { name: "M4A1 | K.I.N.G v7.03", signature: "9C 0C 02 00" }, { name: "M4A1 | Immortal", signature: "AC 33 02 00" },
    { name: "M4A1 | Year Of Tiger", signature: "BC 5A 02 00" }, { name: "M4A1 | Sour", signature: "19 98 02 00" },
    { name: "M4A1 | Mermaid", signature: "32 BF 02 00" }, { name: "M4A1 | Paladin", signature: "74 82 03 00" },
    { name: "M4A1 | Serpent", signature: "96 A9 03 00" }, { name: "M4A1 | Ferocity", signature: "D2 A9 03 00" },
    { name: "M4A1 | Stainless", signature: "DD A9 03 00" }, { name: "M4A1 | Sparkling Gaze", signature: "1F AA 03 00" },
    { name: "M4A1 | Overdrive", signature: "41 AA 03 00" }, { name: "M4A1 | Impact", signature: "52 AA 03 00" },
    { name: "M4A1 | Tempest", signature: "72 AA 03 00" }
  ],
  "M16": [
    { name: "M16 | Camouflage", signature: "99 B7 00 00" }, { name: "M16 | Winged", signature: "9A B7 00 00" },
    { name: "M16 | Facet", signature: "9B B7 00 00" }, { name: "M16 | Iron Will", signature: "EC 71 01 00" },
    { name: "M16 | 4 Years", signature: "FC 98 01 00" }, { name: "M16 | Triumphant", signature: "2C 0E 02 00" },
    { name: "M16 | Needle", signature: "1A 98 02 00" }, { name: "M16 | Muraena", signature: "33 BF 02 00" },
    { name: "M16 | Retro Arcade", signature: "47 0D 03 00" }, { name: "M16 | Sharpshooter", signature: "52 34 03 00" },
    { name: "M16 | Shogun Stripes", signature: "73 5B 03 00" }, { name: "M16 | Dust Devil", signature: "9A A9 03 00" },
    { name: "M16 | Bigfoot", signature: "B2 A9 03 00" }, { name: "M16 | Sea Glint", signature: "EC A9 03 00" },
    { name: "M16 | Wraithwood", signature: "08 AA 03 00" }, { name: "M16 | Raiva", signature: "31 AA 03 00" },
    { name: "M16 | Mayhem", signature: "3A AA 03 00" }, { name: "M16 | Challenger", signature: "5F AA 03 00" }
  ],
  "M40": [
    { name: "M40 | Quake", signature: "21 CB 00 00" }, { name: "M40 | Pro", signature: "22 CB 00 00" },
    { name: "M40 | Beagle", signature: "23 CB 00 00" }, { name: "M40 | Arctic", signature: "B1 FE 00 00" },
    { name: "M40 | Winter Track", signature: "B2 FE 00 00" }, { name: "M40 | Monster", signature: "C5 25 01 00" },
    { name: "M40 | Thief of The Christmas", signature: "40 5E 02 00" }, { name: "M40 | Stickerbomb", signature: ")__UTOPIA__");
        out.append(R"__UTOPIA__(50 85 02 00" },
    { name: "M40 | Grip", signature: "5B 98 02 00" }, { name: "M40 | Constellations", signature: "25 BF 02 00" },
    { name: "M40 | Impale", signature: "63 5B 03 00" }, { name: "M40 | Wyvern", signature: "75 82 03 00" },
    { name: "M40 | Venom Shade", signature: "A8 A9 03 00" }, { name: "M40 | Disguise", signature: "E0 A9 03 00" },
    { name: "M40 | Daybreak", signature: "E7 A9 03 00" }, { name: "M40 | Skyfall", signature: "F9 A9 03 00" },
    { name: "M40 | Northern Lights", signature: "15 AA 03 00" }, { name: "M40 | Smolder", signature: "32 AA 03 00" },
    { name: "M40 | White Ash", signature: "78 AA 03 00" }
  ],
  "M110": [
    { name: "M110 | Cyber", signature: "F5 B0 00 00" }, { name: "M110 | Transition", signature: "34 4D 01 00" },
    { name: "M110 | Flow", signature: "44 74 01 00" },
    { name: "M110 | Z-07 M.A.R.K.S.M.A.N.", signature: "84 10 02 00" },
    { name: "M110 | Celestial Beast", signature: "94 37 02 00" }, { name: "M110 | Year Of Tiger", signature: "A4 5E 02 00" },
    { name: "M110 | Stickerbomb", signature: "B4 85 02 00" }, { name: "M110 | Pursuit", signature: "1D 98 02 00" },
    { name: "M110 | Themis", signature: "27 BF 02 00" }, { name: "M110 | Tech Shard", signature: "64 5B 03 00" },
    { name: "M110 | Harbinger", signature: "97 A9 03 00" }, { name: "M110 | Reach Keeper", signature: "C9 A9 03 00" },
    { name: "M110 | Dark Pact", signature: "06 AA 03 00" }, { name: "M110 | Grid", signature: "2A AA 03 00" }
  ],
  "P90": [
    { name: "P90 | Radiation", signature: "B9 88 00 00" }, { name: "P90 | Ghoul", signature: "BA 88 00 00" },
    { name: "P90 | Fissure", signature: "BB 88 00 00" }, { name: "P90 | Pilot", signature: "BC 88 00 00" },
    { name: "P90 | Jungle", signature: "EE A9 00 00" }, { name: "P90 | Samurai", signature: "38 46 01 00" },
    { name: "P90 | Iron Will", signature: "3C 6D 01 00" }, { name: "P90 | R.O.N.I.N. mk9", signature: "7C 09 02 00" },
    { name: "P90 | Z-50 F.U.J.I.N.", signature: "7D 09 02 00" }, { name: "P90 | Oops", signature: "21 98 02 00" },
    { name: "P90 | Purple Mist", signature: "46 0D 03 00" }, { name: "P90 | Clash", signature: "71 5B 03 00" },
    { name: "P90 | Dragon Flame", signature: "77 82 03 00" }, { name: "P90 | Nebula", signature: "8F A9 03 00" },
    { name: "P90 | Revenant", signature: "AA A9 03 00" }, { name: "P90 | Fusion Core", signature: "CF A9 03 00" },
    { name: "P90 | Cold Lead", signature: "D8 A9 03 00" }, { name: "P90 | Noir", signature: "40 AA 03 00" },
    { name: "P90 | Oracle", signature: "55 AA 03 00" }, { name: "P90 | Unstoppable", signature: "11 AA 03 00" },
    { name: "P90 | Foxfire", signature: "75 AA 03 00" }
  ],
  "UMP45": [
    { name: "UMP45 | Cyberpunk", signature: "01 7D 00 00" }, { name: "UMP45 | Pixel", signature: "02 7D 00 00" },
    { name: "UMP45 | Shark", signature: "03 7D 00 00" }, { name: "UMP45 | Winged", signature: "04 7D 00 00" },
    { name: "UMP45 | Beast", signature: "05 7D 00 00" }, { name: "UMP45 | Iron", signature: "06 7D 00 00" },
    { name: "UMP45 | Pixel V2", signature: "C1 A8 00 00" }, { name: "UMP45 | Cerberus", signature: "C2 A8 00 00" },
    { name: "UMP45 | Gas", signature: "F8 1D 01 00" }, { name: "UMP45 | White Carbon", signature: "F9 1D 01 00" },
    { name: "UMP45 | Geometric", signature: "00 45 01 00" }, { name: "UMP45 | Spirit", signature: "01 45 01 00" },
    { name: "UMP45 | 4 Years", signature: "20 93 01 00" }, { name: "UMP45 | Peaceful Dream", signature: "40 E1 01 00" },
    { name: "UMP45 | Luminous", signature: "42 0D 03 00" }, { name: "UMP45 | Warchief", signature: "79 82 03 00" },
    { name: "UMP45 | Arid", signature: "92 A9 03 00" }, { name: "UMP45 | Industrial", signature: "CC A9 03 00" },
    { name: "UMP45 | VHS", signature: "D7 A9 03 00" }, { name: "UMP45 | Heatwave", signature: "27 AA 03 00" },
    { name: "UMP45 | Smelter", signature: "5C AA 03 00" }
  ],
  "MP5": [
    { name: "MP5 | Project Z9", signature: "8A 1F 01 00" }, { name: "MP5 | Reactor", signature: "8B 1F 01 00" },
    { name: "MP5 | Zone", signature: "8C 1F 01 00" }, { name: "MP5 | Northern Fury", signature: "A0 6D 01 00" },
    { name: "MP5 | 4 Years", signature: "4C 94 01 00" }, { name: "MP5 | Dusk", signature: "1F 98 02 00" },
    { name: "MP5 | Gorgon", signature: "2A BF 02 00" }, { name: "MP5 | Space Blaster", signature: "45 0D 03 00" },
    { name: "MP5 | Vector", signature: "62 5B 03 00" }, { name: "MP5 | Insanity", signature: "A3 A9 03 00" },
    { name: "MP5 | Silver Plated", signature: "D9 A9 03 00" }, { name: "MP5 | Water Gun", signature: "E9 A9 03 00" },
    { name: "MP5 | Tiles", signature: "2B AA 03 00" }, { name: "MP5 | Iron", signature: "34 AA 03 00" },
    { name: "MP5 | Blueprint", signature: "4E AA 03 00" }, { name: "MP5 | Clouds", signature: "71 AA 03 00" }
  ],
  "MP7": [
    { name: "MP7 | Offroad", signature: "D1 84 00 00" }, { name: "MP7 | Arcade", signature: "D2 84 00 00" },
    { name: "MP7 | 2 Years", signature: "D3 84 00 00" }, { name: "MP7 | 2 Years Red", signature: "D4 84 00 00" },
    { name: "MP7 | Thorn", signature: "89 A9 00 00" }, { name: "MP7 | Lich", signature: "8A A9 00 00" },
    { name: "MP7 | Winter Sport", signature: "A9 F7 00 00" }, { name: "MP7 | Revival", signature: "C8 45 01 00" },
    { name: "MP7 | Graffiti", signature: "D2 45 01 00" },
    { name: "MP7 | Banana", signature: "D3 45 01 00" }, { name: "MP7 | Blizzard", signature: "D8 6C 01 00" },
    { name: "MP7 | Palace", signature: "08 E2 01 00" }, { name: "MP7 | Stickerbomb", signature: "48 7E 02 00" },
    { name: "MP7 | Dawn", signature: "20 98 02 00" }, { name: "MP7 | Space Blaster", signature: "44 0D 03 00" },
    { name: "MP7 | Precision", signature: "6A 5B 03 00" }, { name: "MP7 | Ridge", signature: "90 A9 03 00" },
    { name: "MP7 | Festal Wrap", signature: "B4 A9 03 00" }, { name: "MP7 | Fright", signature: "E3 A9 03 00" },
    { name: "MP7 | Rebellion", signature: "F7 A9 03 00" }, { name: "MP7 | R1NA", signature: "68 AA 03 00" }
  ],
  "Akimbo Uzi": [
    { name: "Akimbo Uzi | Spray", signature: "2C AA 03 00" }, { name: "Akimbo Uzi | Toco", signature: "2F AA 03 00" },
    { name: "Akimbo Uzi | Skull", signature: "3B AA 03 00" }, { name: "Akimbo Uzi | Overdrive Red", signature: "44 AA 03 00" },
    { name: "Akimbo Uzi | Streak", signature: "4A AA 03 00" }, { name: "Akimbo Uzi | Ravage", signature: "59 AA 03 00" },
    { name: "Akimbo Uzi | Yokai", signature: "6A AA 03 00" }
  ],
  "Deagle": [
    { name: "Deagle | Capt Morgan", signature: "99 3A 00 00" }, { name: "Deagle | Blood", signature: "9A 3A 00 00" },
    { name: "Deagle | Predator", signature: "9B 3A 00 00" }, { name: "Deagle | Red Dragon", signature: "9C 3A 00 00" },
    { name: "Deagle | Winner", signature: "9D 3A 00 00" }, { name: "Deagle | Dragon Glass", signature: "9E 3A 00 00" },
    { name: "Deagle | Thunder", signature: "9F 3A 00 00" }, { name: "Deagle | Ace", signature: "1E A2 00 00" },
    { name: "Deagle | Orochi", signature: "9C DA 01 00" }, { name: "Deagle | Mafia", signature: "AC 01 02 00" },
    { name: "Deagle | Piranha", signature: "13 98 02 00" }, { name: "Deagle | Glory", signature: "14 98 02 00" },
    { name: "Deagle | Infection", signature: "32 E6 02 00" }, { name: "Deagle | Hunter", signature: "51 34 03 00" },
    { name: "Deagle | Venator", signature: "74 5B 03 00" }, { name: "Deagle | Dust Devil", signature: "98 A9 03 00" },
    { name: "Deagle | Aureate", signature: "9C A9 03 00" }, { name: "Deagle | Fusion Core", signature: "D1 A9 03 00" },
    { name: "Deagle | Violet Flame", signature: "DC A9 03 00" }, { name: "Deagle | Vermilion", signature: "23 AA 03 00" },
    { name: "Deagle | Eclipse", signature: "42 AA 03 00" }, { name: "Deagle | Gambit", signature: "56 AA 03 00" },
    { name: "Deagle | Blossom", signature: "79 AA 03 00" }
  ],
  "P350": [
    { name: "P350 | Cyber", signature: "C9 32 00 00" }, { name: "P350 | Forest Spirit", signature: "CB 32 00 00" },
    { name: "P350 | Rally", signature: "CC 32 00 00" }, { )__UTOPIA__");
        out.append(R"__UTOPIA__(name: "P350 | Skull", signature: "CD 32 00 00" },
    { name: "P350 | Poison", signature: "8A 16 01 00" }, { name: "P350 | Autumn", signature: "94 3D 01 00" },
    { name: "P350 | Nano", signature: "AB 3D 01 00" }, { name: "P350 | Blizzard", signature: "A4 64 01 00" },
    { name: "P350 | 4 Years", signature: "B4 8B 01 00" }, { name: "P350 | Oni", signature: "D4 D9 01 00" },
    { name: "P350 | Tag King", signature: "22 98 02 00" }, { name: "P350 | Raider", signature: "35 E6 02 00" },
    { name: "P350 | Rhino", signature: "67 5B 03 00" }, { name: "P350 | Sandspirit", signature: "94 A9 03 00" },
    { name: "P350 | Festal Wrap", signature: "B6 A9 03 00" }, { name: "P350 | Vitrum", signature: "D4 A9 03 00" },
    { name: "P350 | Gearshift", signature: "F8 A9 03 00" }, { name: "P350 | Ink Spree", signature: "26 AA 03 00" },
    { name: "P350 | Ooze", signature: "3F AA 03 00" }, { name: "P350 | Impact", signature: "51 AA 03 00" },
    { name: "P350 | Silver Wing", signature: "6D AA 03 00" }
  ],
  "TEC9": [
    { name: "TEC9 | Fable", signature: "85 A2 00 00" }, { name: "TEC9 | Splinter Storm", signature: "91 C9 00 00" },
    { name: "TEC9 | Necromancer", signature: "A1 F0 00 00" }, { name: "TEC9 | Reactor", signature: "B7 17 01 00" },
    { name: "TEC9 | Dalmatian", signature: "CD 3E 01 00" }, { name: "TEC9 | Tropic", signature: "00 DB 01 00" },
    { name: "TEC9 | Restless", signature: "20 29 02 00" }, { name: "TEC9 | Royal Frost", signature: "30 50 02 00" },
    { name: "TEC9 | Stickerbomb", signature: "40 77 02 00" }, { name: "TEC9 | Needle", signature: "23 98 02 00" },
    { name: "TEC9 | Splash", signature: "2F BF 02 00" }, { name: "TEC9 | Tie Dye", signature: "6D 5B 03 00" },
    { name: "TEC9 | Glitch", signature: "81 A9 03 00" }, { name: "TEC9 | Verglas", signature: "AE A9 03 00" },
    { name: "TEC9 | Disguise", signature: "E2 A9 03 00" }, { name: "TEC9 | Gangster", signature: "FB A9 03 00" },
    { name: "TEC9 | Night Slayer", signature: "13 AA 03 00" }, { name: "TEC9 | Ultimatum", signature: "37 AA 03 00" },
    { name: "TEC9 | Iris", signature: "5E AA 03 00" }, { name: "TEC9 | Blossom", signature: "6B AA 03 00" }
  ],
  "Five-Seven": [
    { name: "Five-Seven | Venom", signature: "E5 A2 00 00" }, { name: "Five-Seven | Tactical", signature: "E7 A2 00 00" },
    { name: "Five-Seven | Camo Storm", signature: "F5 C9 00 00" }, { name: "Five-Seven | Poison", signature: "15 18 01 00" },
    { name: "Five-Seven | Zone", signature: "16 18 01 00" }, { name: "Five-Seven | Rush", signature: "24 3F 01 00" },
    { name: "Five-Seven | Wraith", signature: "3E 3F 01 00" },
    { name: "Five-Seven | Enforcer", signature: "74 02 02 00" }, { name: "Five-Seven | Demonic Fog", signature: "84 29 02 00" },
    { name: "Five-Seven | Royal Frost", signature: "94 50 02 00" }, { name: "Five-Seven | Zap", signature: "17 98 02 00" },
    { name: "Five-Seven | Octopus", signature: "2D BF 02 00" }, { name: "Five-Seven | Ophidian", signature: "72 82 03 00" },
    { name: "Five-Seven | Hellspawn", signature: "A9 A9 03 00" }, { name: "Five-Seven | Toxic", signature: "CB A9 03 00" },
    { name: "Five-Seven | Corrosion", signature: "DA A9 03 00" }, { name: "Five-Seven | Polymer", signature: "F4 A9 03 00" },
    { name: "Five-Seven | Pink Shot", signature: "14 AA 03 00" }, { name: "Five-Seven | Vines", signature: "5D AA 03 00" },
    { name: "Five-Seven | Aquamarine", signature: "35 AA 03 00" }
  ],
  "Knifes": [
    { name: "M9 Bayonet | Blue Blood", signature: "59 15 01 00" }, { name: "M9 Bayonet | Ancient", signature: "5A 15 01 00" },
    { name: "M9 Bayonet | Scratch", signature: "5B 15 01 00" }, { name: "M9 Bayonet | Universe", signature: "5C 15 01 00" },
    { name: "M9 Bayonet | Dragon Glass", signature: "5D 15 01 00" },
    { name: "Karambit | Claw", signature: "42 19 01 00" }, { name: "Karambit | Gold", signature: "43 19 01 00" },
    { name: "Karambit | Dragon Glass", signature: "44 19 01 00" }, { name: "Karambit | Scratch", signature: "46 19 01 00" },
    { name: "Karambit | Universe", signature: "47 19 01 00" },
    { name: "jKommando | Ancient", signature: "2A 1D 01 00" }, { name: "jKommando | Reaper", signature: "2B 1D 01 00" },
    { name: "jKommando | Floral", signature: "2C 1D 01 00" }, { name: "jKommando | Luxury", signature: "2E 1D 01 00" },
    { name: "Butterfly | Legacy", signature: "8E B9 00 00" }, { name: "Butterfly | Dragon Glass", signature: "8F B9 00 00" },
    { name: "Butterfly | Black Widow", signature: "90 B9 00 00" }, { name: "Butterfly | Starfall", signature: "91 B9 00 00" },
    { name: "Butterfly | Cold Flame", signature: "E1 73 01 00" }, { name: "Butterfly | New 1", signature: "9D E0 00 00" },
    { name: "Flip | New 1", signature: "75 08 01 00" }, { name: "Flip | New 2", signature: "76 08 01 00" },
    { name: "Flip | New 3", signature: "77 08 01 00" }, { name: "Flip | New 4", signature: "78 08 01 00" },
    { name: "Flip | New 5", signature: "79 08 01 00" },
    { name: "Kunai | Bone", signature: "F5 2F 01 00" }, { name: "Kunai | Luxury", signature: "F6 2F 01 00" },
    { name: "Kunai | Poison", signature: "F7 2F 01 00" }, { name: "Kunai | Radiation", signature: "F8 2F 01 00" },
    { name: "Kunai | Reaper", signature: "F9 2F 01 00" },
    { name: "Scorpion | Camouflage", signature: "6F 57 01 00" }, { name: "Scorpion | Green", signature: "70 57 01 00" },
    { name: "Scorpion | Scratch", signature: "71 57 01 00" }, { name: "Scorpion | Sky", signature: "72 57 01 00" },
    { name: "Tanto | Dojo", signature: "10 1B 02 00" }, { name: "Tanto | Mafia", signature: "11 1B 02 00" },
    { name: "Tanto | Malachite", signature: "12 1B 02 00" }, { name: "Tanto | Pearl Abyss", signature: "13 1B 02 00" },
    { name: "Tanto | Transistor", signature: "14 1B 02 00" }, { name: "Tanto | Flow", signature: "15 1B 02 00" },
    { name: "Dual Daggers | Acid", signature: "25 98 02 00" }, { name: "Dual Daggers | Demonic Steel", signature: "26 98 02 00" },
    { name: "Dual Daggers | Grunge", signature: "27 98 02 00" }, { name: "Dual Daggers | Molten", signature: "28 98 02 00" },
    { name: "Kukri | Ares", signature: "36 BF 02 00" }, { name: "Kukri | Eagle", signature: "37 BF 02 00" },
    { name: "Kukri | Gold", signature: "38 BF 02 00" }, { name: "Kukri | Silver", signature: "39 BF 02 00" },
    { name: "Kukri | Stars", signature: "3A BF 02 00" }, { name: "Kukri | Stone", signature: "3B BF 02 00" },
    { name: "Stiletto | Soul Devourer", signature: "75 5B 03 00" }, { name: "Stiletto | Viper", signature: "76 5B 03 00" },
    { name: "Stiletto | Tie Dye", signature: "77 5B 03 00" }, { name: "Stiletto | Damascus", signature: "78 5B 03 00" },
    { name: "Fang | Flare", signature: "9D A9 03 00" }, { name: "Fang | Serpent", signature: "9E A9 03 00" },
    { name: "Fang | Obsidian", signature: "9F A9 03 00" }, { name: "Fang | Relic", signature: "A0 A9 03 00" },
    { name: "Fang | Aureate", signature: "A1 A9 03 00" }, { name: "Fang | Damascus", signature: "A2 A9 03 00" },
    { name: "Sting | Mimicry", signature: "C0 A9 03 00" }, { name: "Sting | Meld", signature: "C1 A9 03 00" },
    { name: "Sting | Corrode", signature: "C2 A9 03 00" }, { name: "Sting | Fleck", signature: "C3 A9 03 00" },
    { name: "Sting | Shroud", signature: "C4 A9 03 00" }, { name: "Sting | Oil Sheen", signature: "C5 A9 03 00" },
    { name: "Sting | Temper Shades", signature: "C6 A9 03 00" },
    { name: "M9 Bayonet | Kumo", signature: "AC 65 02 00" },
    { name: "M9 Bayonet | Frozen", signature: "4C 7B 01 00" },
    { name: "M9 Bayonet | Digital Burst", signature: "4C 0D 03 00" },
    { name: "M9 Bayonet | Dark Shiver", signature: "BF A9 03 00" },
    { name: "M9 Bayonet | Amber Koi", signature: "1A AA 03 00" },

    { name: "Karambit | Year Of Tiger", signature: "10 66 02 00" },
    { name: "Karambit | Cold Flame", signature: "B0 7B 01 00" },
    { name: "Karambit | Frozen", signature: "B1 7B 01 00" },
    { name: "Karambit | Snow Camo", signature: "B3 7B 01 00" },
    { name: "Karamb)__UTOPIA__");
        out.append(R"__UTOPIA__(it | Purple Camo", signature: "4B 0D 03 00" },
    { name: "Karambit | Nebula", signature: "8E A9 03 00" },
    { name: "Karambit | Pelagia", signature: "EF A9 03 00" },
    { name: "Karambit | Widow's Weave", signature: "03 AA 03 00" },
    { name: "Karambit | Vermilion", signature: "24 AA 03 00" },

    { name: "jKommando | Frozen", signature: "14 7C 01 00" },
    { name: "jKommando | Augustite", signature: "74 66 02 00" },
    { name: "jKommando | Prism", signature: "4F 0D 03 00" },
    { name: "jKommando | Blight", signature: "B8 A9 03 00" },
    { name: "jKommando | Plasma", signature: "04 AA 03 00" },

    { name: "Butterfly | Gambit", signature: "61 AA 03 00" },
    { name: "Butterfly | Kumo", signature: "3C 67 02 00" },
    { name: "Butterfly | Cold Flame", signature: "DC 7C 01 00" },
    { name: "Butterfly | Glitch", signature: "87 A9 03 00" },
    { name: "Butterfly | Saphira", signature: "BB A9 03 00" },
    { name: "Butterfly | Ripple", signature: "02 AA 03 00" },

    { name: "Flip | Holiday Frost", signature: "04 68 02 00" },
    { name: "Flip | Snow Camo", signature: "A4 7D 01 00" },
    { name: "Flip | Magnalium", signature: "8B A9 03 00" },

    { name: "Kunai | Cold Flame", signature: "08 7E 01 00" },
    { name: "Kunai | Snow Camo", signature: "09 7E 01 00" },
    { name: "Kunai | Augustite", signature: "68 68 02 00" },
    { name: "Kunai | Prism", signature: "4E 0D 03 00" },
    { name: "Kunai | Glitch", signature: "88 A9 03 00" },
    { name: "Kunai | Wavesong", signature: "1C AA 03 00" },

    { name: "Scorpion | Cold Flame", signature: "6C 7E 01 00" },
    { name: "Scorpion | Holiday Frost", signature: "CC 68 02 00" },
    { name: "Scorpion | Magnalium", signature: "8A A9 03 00" },
    { name: "Scorpion | Ahau", signature: "F0 A9 03 00" },
    { name: "Scorpion | Neko Joy", signature: "18 AA 03 00" },

    { name: "Tanto | Restless", signature: "20 42 02 00" },
    { name: "Tanto | Year Of Tiger", signature: "30 69 02 00" },
    { name: "Tanto | Retro Arcade", signature: "50 0D 03 00" },
    { name: "Tanto | Glitch", signature: "89 A9 03 00" },
    { name: "Tanto | Frost Nova", signature: "BD A9 03 00" },
    { name: "Tanto | Hanami", signature: "17 AA 03 00" },
    { name: "Tanto | Celestial Tiger", signature: "62 AA 03 00" },
    { name: "Tanto | Solstice", signature: "F2 A9 03 00" },
    { name: "Tanto | Blossom", signature: "7B AA 03 00" },

    { name: "Dual Daggers | Harmony", signature: "20 BF 02 00" },
    { name: "Dual Daggers | Jaws", signature: "3C BF 02 00" },
    { name: "Dual Daggers | Retro Arcade", signature: "51 0D 03 00" },
    { name: "Dual Daggers | Frost Nova", signature: "BC A9 03 00" },
    { name: "Dual Daggers | Contagion", signature: "01 AA 03 00" },
    { name: "Dual Daggers | Tiki", signature: "ED A9 03 00" },

    { name: "Stiletto | Flux", signature: "8C A9 03 00" },
    { name: "Stiletto | Dark Shiver", signature: "BE A9 03 00" },
    { name: "Stiletto | Voidroot", signature: "19 AA 03 00" },

    { name: "Fang | Haunt", signature: "AD A9 03 00" },
    { name: "Fang | Saphira", signature: "BA A9 03 00" },
    { name: "Fang | Wavesong", signature: "1B AA 03 00" },

    { name: "Sting | Pelagia", signature: "F1 A9 03 00" },
    { name: "Sting | Arcane Surge", signature: "05 AA 03 00" },

    { name: "M9 Bayonet | Twilight", signature: "A8 AA 03 00" },
    { name: "M9 Bayonet | Poison", signature: "A7 AA 03 00" },
    { name: "M9 Bayonet | Sketch", signature: "A5 AA 03 00" },
    { name: "M9 Bayonet | Citrine", signature: "A6 AA 03 00" },
    { name: "Butterfly | Wild West", signature: "BF AA 03 00" },
    { name: "Mantis | Glacier", signature: "BD AA 03 00" },
    { name: "Mantis | Eclipse", signature: "46 AA 03 00" },
    { name: "Mantis | Citrine", signature: "47 AA 03 00" },
    { name: "Mantis | Nest", signature: "48 AA 03 00" },
    { name: "Mantis | Genesis", signature: "49 AA 03 00" },
    { name: "Mantis | Impact", signature: "53 AA 03 00" },
    { name: "Mantis | Yokai", signature: "65 AA 03 00" },
    { name: "Karambit | Hologram", signature: "A2 AA 03 00" },
    { name: "Kunai | Fire Horse", signature: "BE AA 03 00" },
    { name: "Fang | Ice Storm", signature: "C1 AA 03 00" },
    { name: "Kukri | Pixel Glass", signature: "C0 AA 03 00" },
    { name: "Stiletto | Empyrean", signature: "C2 AA 03 00" }
  ],
  "Gloves": [
    { name: "Gloves | Phoenix", signature: "B8 0B 00 00" }, { name: "Gloves | Autumn", signature: "B9 0B 00 00" },
    { name: "Gloves | Geometric", signature: "BA 0B 00 00" }, { name: "Gloves | Retro Wave", signature: "BB 0B 00 00" },
    { name: "Gloves | Living Flame", signature: "BC 0B 00 00" }, { name: "Gloves | Neuro", signature: "BD 0B 00 00" },
    { name: "Gloves | Burning Fists", signature: "BE 0B 00 00" }, { name: "Gloves | Pun", signature: "BF 0B 00 00" },
    { name: "Gloves | Champion", signature: "C0 0B 00 00" }, { name: "Gloves | Steam Rider", signature: "C1 0B 00 00" },
    { name: "Gloves | Year Of Tiger", signature: "C2 0B 00 00" }, { name: "Gloves | Acid", signature: "C3 0B 00 00" },
    { name: "Gloves | Camo", signature: "C4 0B 00 00" }, { name: "Gloves | Fossil", signature: "C5 0B 00 00" },
    { name: "Gloves | Handcraft", signature: "C6 0B 00 00" }, { name: "Gloves | Raider", signature: "C7 0B 00 00" },
    { name: "Gloves | Thug", signature: "C8 0B 00 00" }, { name: "Gloves | Templar", signature: "C9 0B 00 00" },
    { name: "Gloves | X-Ray", signature: "CA 0B 00 00" }, { name: "Gloves | Onyx", signature: "CB 0B 00 00" },
    { name: "Gloves | Tan Hide", signature: "CC 0B 00 00" }, { name: "Gloves | Dragon Scale", signature: "CD 0B 00 00" },
    { name: "Gloves | Royal Rose", signature: "CE 0B 00 00" }, { name: "Gloves | Flux", signature: "CF 0B 00 00" },
    { name: "Gloves | Shatter", signature: "D0 0B 00 00" }, { name: "Gloves | Haunt", signature: "D1 0B 00 00" },
    { name: "Gloves | Plague", signature: "D2 0B 00 00" }, { name: "Gloves | Acid Veil", signature: "D3 0B 00 00" },
    { name: "Gloves | Immolation", signature: "D4 0B 00 00" }, { name: "Gloves | Stream", signature: "D6 0B 00 00" },
    { name: "Gloves | Artificer", signature: "D7 0B 00 00" }, { name: "Gloves | Dragon Glass", signature: "D8 0B 00 00" },
    { name: "Gloves | Mimicry", signature: "D9 0B 00 00" }, { name: "Gloves | Rebellion", signature: "DA 0B 00 00" },
    { name: "Gloves | Utility", signature: "DB 0B 00 00" }, { name: "Gloves | Ironclad", signature: "DC 0B 00 00" },
    { name: "Gloves | Spectral", signature: "DD 0B 00 00" }, { name: "Gloves | Gangster", signature: "DE 0B 00 00" },
    { name: "Gloves | Polymer", signature: "DF 0B 00 00" }, { name: "Gloves | Hanami", signature: "E0 0B 00 00" },
    { name: "Gloves | Feral", signature: "E1 0B 00 00" }, { name: "Gloves | Marble", signature: "E2 0B 00 00" },
    { name: "Gloves | Slash", signature: "E3 0B 00 00" }, { name: "Gloves | Frond", signature: "E4 0B 00 00" },
    { name: "Gloves | Spray", signature: "E5 0B 00 00" }, { name: "Gloves | Flicker", signature: "E6 0B 00 00" },
    { name: "Gloves | Impulse", signature: "E7 0B 00 00" }, { name: "Gloves | Ravage", signature: "E8 0B 00 00" },
    { name: "Gloves | Dread", signature: "E9 0B 00 00" }, { name: "Gloves | Ritual", signature: "EA 0B 00 00" },
    { name: "Gloves | White Camo", signature: "EB 0B 00 00" }, { name: "Gloves | Gambit", signature: "EC 0B 00 00" },
    { name: "Gloves | Tessera", signature: "ED 0B 00 00" }
  ],
  "VAL": [
    { name: "VAL | Forge", signature: "CA A9 03 00" }, { name: "VAL | Oil Sheen", signature: "D0 A9 03 00" },
    { name: "VAL | Joker", signature: "DE A9 03 00" }, { name: "VAL | Gilded Gale", signature: "E5 A9 03 00" },
    { name: "VAL | Solstice", signature: "EB A9 03 00" }, { name: "VAL | Widow's Weave", signature: "0B AA 03 00" },
    { name: "VAL | Night City", signature: "FA A9 03 00" }, { name: "VAL | Ronin", signature: "1E AA 03 00" },
    { name: "VAL | Orbit", signature: "5A AA 03 00" }
  ],
  "FAMAS": [
    { name: )__UTOPIA__");
        out.append(R"__UTOPIA__("FAMAS | Beagle", signature: "81 BB 00 00" }, { name: "FAMAS | Fury", signature: "82 BB 00 00" },
    { name: "FAMAS | Hull", signature: "83 BB 00 00" }, { name: "FAMAS | Monster", signature: "30 24 01 00" },
    { name: "FAMAS | Autumn", signature: "40 4B 01 00" }, { name: "FAMAS | Anger", signature: "80 E7 01 00" },
    { name: "FAMAS | Christmas Symbol", signature: "B0 5C 02 00" }, { name: "FAMAS | Gunsmoke", signature: "16 98 02 00" },
    { name: "FAMAS | Handcraft", signature: "33 E6 02 00" }, { name: "FAMAS | Stellar Blitz", signature: "85 A9 03 00" },
    { name: "FAMAS | Snow Storm", signature: "B0 A9 03 00" }, { name: "FAMAS | Battle Steel", signature: "D5 A9 03 00" },
    { name: "FAMAS | Oxide", signature: "F6 A9 03 00" }, { name: "FAMAS | Feral", signature: "2E AA 03 00" },
    { name: "FAMAS | Ritual", signature: "58 AA 03 00" }
  ],
  "FNFAL": [
    { name: "FN FAL | Leather", signature: "65 AF 00 00" }, { name: "FN FAL | Acid Carbon", signature: "66 AF 00 00" },
    { name: "FN FAL | Tactical", signature: "67 AF 00 00" }, { name: "FN FAL | Phoenix Risen", signature: "A4 4B 01 00" },
    { name: "FN FAL | Aquamarine", signature: "AA 4B 01 00" }, { name: "FN FAL | Christmas Symbol", signature: "14 5D 02 00" },
    { name: "FN FAL | Basilisk", signature: "31 BF 02 00" }, { name: "FN FAL | Red Hot", signature: "66 5B 03 00" },
    { name: "FN FAL | Scaleskitter", signature: "91 A9 03 00" }, { name: "FN FAL | Verglas", signature: "AF A9 03 00" },
    { name: "FN FAL | Dusk Tide", signature: "EA A9 03 00" }, { name: "FN FAL | Pro", signature: "3C AA 03 00" },
    { name: "FN FAL | Splash", signature: "60 AA 03 00" }, { name: "FN FAL | Astral Rift", signature: "0A AA 03 00" },
    { name: "FN FAL | Charred Wood", signature: "28 AA 03 00" }
  ],
  "MAC10": [
    { name: "MAC10 | Argo", signature: "28 BF 02 00" }, { name: "MAC10 | Constellations", signature: "29 BF 02 00" },
    { name: "MAC10 | Fatal Combo", signature: "34 BF 02 00" }, { name: "MAC10 | Melt Away", signature: "34 E6 02 00" },
    { name: "MAC10 | Purple Mist", signature: "48 0D 03 00" }, { name: "MAC10 | Noxious", signature: "61 5B 03 00" },
    { name: "MAC10 | Shogun Stripes", signature: "6E 5B 03 00" }, { name: "MAC10 | Wild Rage", signature: "76 82 03 00" },
    { name: "MAC10 | Arid", signature: "93 A9 03 00" }, { name: "MAC10 | Corrode", signature: "C7 A9 03 00" },
    { name: "MAC10 | Ruby Shadow", signature: "F3 A9 03 00" }, { name: "MAC10 | Arcane Surge", signature: "09 AA 03 00" },
    { name: "MAC10 | Pixel Camouflage", signature: "33 AA 03 00" }, { name: "MAC10 | Tempest", signature: "77 AA 03 00" }
  ],
  "Fabm": [
    { name: "FabM | Reactor", signature: "BA 29 01 00" }, { name: "FabM | Flight", signature: "1C 51 01 00" },
    { name: "FabM | Waste", signature: "2D 51 01 00" }, { name: "FabM | Parrot", signature: "2E 51 01 00" },
    { name: "FabM | Cursed Fire", signature: "5C ED 01 00" }, { name: "FabM | Death Herald", signature: "7C 3B 02 00" },
    { name: "FabM | Thief of the Christmas", signature: "8C 62 02 00" }, { name: "FabM | BOOM", signature: "15 98 02 00" },
    { name: "FabM | Hercules", signature: "23 BF 02 00" }, { name: "FabM | Cranium", signature: "82 A9 03 00" },
    { name: "FabM | Tindalos", signature: "A6 A9 03 00" }, { name: "FabM | Vein", signature: "D3 A9 03 00" },
    { name: "FabM | Gangster", signature: "FD A9 03 00" }, { name: "FabM | Streak", signature: "4B AA 03 00" },
    { name: "FabM | Undertow", signature: "6F AA 03 00" }, { name: "FabM | Mayhem", signature: "36 AA 03 00" }
  ],
  "SM1014": [
    { name: "SM1014 | Blaster", signature: "F6 B0 00 00" }, { name: "SM1014 | Facet", signature: "31 F2 00 00" },
    { name: "SM1014 | Pathfinder", signature: "32 F2 00 00" }, { name: "SM1014 | Necromancer", signature: "33 F2 00 00" },
    { name: "SM1014 | Northern", signature: "34 F2 00 00" }, { name: "SM1014 | Quake", signature: "35 F2 00 00" },
    { name: "SM1014 | Branches", signature: "36 F2 00 00" }, { name: "SM1014 | Arctic", signature: "99 02 01 00" },
    { name: "SM1014 | Wave", signature: "C8 50 01 00" }, { name: "SM1014 | Tropic", signature: "F9 EC 01 00" },
    { name: "SM1014 | Bolt", signature: "1E 98 02 00" }, { name: "SM1014 | Fatal Combo", signature: "2E BF 02 00" },
    { name: "SM1014 | Serpent", signature: "95 A9 03 00" }, { name: "SM1014 | Freezing Gasp", signature: "B7 A9 03 00" },
    { name: "SM1014 | Triton", signature: "E8 A9 03 00" }, { name: "SM1014 | Wasp", signature: "3D AA 03 00" },
    { name: "SM1014 | Piranha", signature: "57 AA 03 00" }, { name: "SM1014 | Falling Leaves", signature: "76 AA 03 00" }
  ],
  "SPAS": [
    { name: "SPAS | Griffin", signature: "2B BF 02 00" }, { name: "SPAS | Zeus", signature: "2C BF 02 00" },
    { name: "SPAS | Octopus", signature: "35 BF 02 00" }, { name: "SPAS | Raider", signature: "36 E6 02 00" },
    { name: "SPAS | Vibe", signature: "43 0D 03 00" }, { name: "SPAS | Vesper Haze", signature: "65 5B 03 00" },
    { name: "SPAS | Taint", signature: "72 5B 03 00" }, { name: "SPAS | Unicorn", signature: "78 82 03 00" },
    { name: "SPAS | Dangerous", signature: "CE A9 03 00" }, { name: "SPAS | Tensai", signature: "1D AA 03 00" },
    { name: "SPAS | Glide", signature: "30 AA 03 00" }
  ],
  "M60": [
    { name: "M60 | Grunge", signature: "C0 ED 01 00" }, { name: "M60 | Steam Beast", signature: "C1 ED 01 00" },
    { name: "M60 | Mecha", signature: "D0 14 02 00" }, { name: "M60 | Y-20 RAIJIN", signature: "D1 14 02 00" },
    { name: "M60 | Demonic Fog", signature: "E0 3B 02 00" }, { name: "M60 | Turret", signature: "1C 98 02 00" },
    { name: "M60 | Ares", signature: "26 BF 02 00" }, { name: "M60 | Spaceware", signature: "83 A9 03 00" },
    { name: "M60 | Quantum", signature: "A4 A9 03 00" }, { name: "M60 | Fatal", signature: "CD A9 03 00" },
    { name: "M60 | Warp", signature: "29 AA 03 00" }, { name: "M60 | Copper", signature: "39 AA 03 00" },
    { name: "M60 | Flex", signature: "4D AA 03 00" }
  ],
  "Berettas": [
    { name: "Berettas | Soul Devourer", signature: "6F 5B 03 00" }, { name: "Berettas | Damascus", signature: "70 5B 03 00" },
    { name: "Berettas | Blazing Maw", signature: "7B 82 03 00" }, { name: "Berettas | Royal Rose", signature: "7C 82 03 00" },
    { name: "Berettas | Hexagon", signature: "84 A9 03 00" }, { name: "Berettas | Hybrid", signature: "A5 A9 03 00" },
    { name: "Berettas | Lumos Shard", signature: "B1 A9 03 00" }, { name: "Berettas | Artifacts", signature: "D6 A9 03 00" },
    { name: "Berettas | Construction", signature: "F5 A9 03 00" }, { name: "Berettas | Verdict", signature: "38 AA 03 00" },
    { name: "Berettas | Cascade", signature: "70 AA 03 00" }
  ],
  "Mallard": [
    { name: "Mallard | Ascend", signature: "6C AA 03 00" }, { name: "Mallard | Falling Leaves", signature: "73 AA 03 00" }
  ]
};

const DISPLAY_NAME_OVERRIDES_BY_ID = {
  '9D E0 00 00': 'Butterfly | Firestorm',
  '75 08 01 00': 'Flip | Dragon Glass',
  '76 08 01 00': 'Flip | Arctic',
  '77 08 01 00': 'Flip | Stone Cold',
  '78 08 01 00': 'Flip | Vortex',
  '79 08 01 00': 'Flip | Frozen',
  '6F 57 01 00': 'Scorpion | Veil',
  '70 57 01 00': 'Scorpion | Sea Eye',
  '72 57 01 00': 'Scorpion | Starfall',
  '11 1B 02 00': 'Tanto | Yakuza',
  '37 BF 02 00': 'Kukri | Prophet',
  '38 BF 02 00': 'Kukri | Gold Trim',
  '39 BF 02 00': 'Kukri | Antique Silver',
  '3A BF 02 00': 'Kukri | Constellations',
  '3B BF 02 00': 'Kukri | Divine Power',
  'AD EE 00 00': 'G22 | Frozen',
  '11 EF 00 00': 'USP | Stone Cold',
  '3E 3D 01 00': 'USP | Line',
  '3F 3D 01 00': 'USP | Ray',
  '56 34 03 00': 'USP | Stone Cold',
  'F5 A9 03 00': 'Berettas | Construction Sector',
  'C9 32 00 00': 'P350 | Neon',
  '8A 16 01 00': 'P350 | Radiation',
  '99 3A 00 00': 'Deagle | Morgan',
  'AC 01 02 00': 'Deagle | Yakuza',
  '2D 51 01 00': 'FabM | Waste',
  '8C 62 02 00': 'FabM | Thief of the Christmas',
  '91 C9 00 00': 'TEC9 | Splinter Storm',
  'A1 F0 00 00': 'TEC9 | Necromancer',
  'CD 3E 01 00': )__UTOPIA__");
        out.append(R"__UTOPIA__('TEC9 | Dalmatian',
  '30 50 02 00': 'TEC9 | Royal Frost',
  'F5 C9 00 00': 'Five-Seven | Camo Storm',
  '94 50 02 00': 'Five-Seven | Royal Frost',
  '3E 3F 01 00': 'Five-Seven | Wraith',
  '34 F2 00 00': 'SM1014 | Northern',
  '99 02 01 00': 'SM1014 | Arctic',
  'C8 50 01 00': 'SM1014 | Wave',
  '2E BF 02 00': 'SM1014 | Fatal Combo',
  'D1 14 02 00': 'M60 | Y-20 RAIJIN',
  'A4 A9 03 00': 'M60 | Quantum',
  '34 BF 02 00': 'MAC10 | Fatal Combo',
  '33 AA 03 00': 'MAC10 | Pixel Camouflage',
  'A9 F7 00 00': 'MP7 | Winter Sport',
  'D2 45 01 00': 'MP7 | Graffiti',
  'D3 45 01 00': 'MP7 | Banana',
  '08 E2 01 00': 'MP7 | Palace',
};

const RARITY_OVERRIDES_BY_SIGNATURE = {
  '43 19 01 00': 'nameless',
  'C0 A9 03 00': 'nameless',
};


const RARITY_OVERRIDES_BY_NAME = {
  'berettas|artifacts': 'common',
  'desert eagle|thunder': 'common',
  'desert eagle|glory': 'common',
  'five-seven|zap': 'common',
  'five-seven|aquamarine': 'common',
  'g22|pixel camouflage': 'common',
  'g22|pattern': 'common',
  'g22|scale': 'common',
  'p350|savannah': 'common',
  'p350|vitrum': 'common',
  'tec-9|dalmatian': 'common',
  'tec-9|smoldering coal': 'common',
  'usp|line': 'common',
  'mac10|pixel camouflage': 'common',
  'mp5|iron': 'common',
  'mp7|thorn': 'common',
  'mp7|precision': 'common',
  'p90|fissure': 'common',
  'p90|pilot': 'common',
  'p90|jungle': 'common',
  'ump45|pixel': 'common',
  'ump45|iron': 'common',
  'akr|tiger': 'common',
  'akr12|roar': 'common',
  'famas|battle steel': 'common',
  'fn fal|acid carbon': 'common',
  'fn fal|aquamarine': 'common',
  'fn fal|red-hot': 'common',
  'm4|tiger': 'common',
  'm16|bastion': 'common',
  'fabm|waste': 'common',
  'fabm|cursed fire': 'common',
  'fabm|vein': 'common',
  'm60|turret': 'common',
  'sm1014|northern camouflage': 'common',
  'sm1014|branches': 'common',
  'sm1014|blaster': 'common',
  'sm1014|bolt': 'common',
  'spas|umbra': 'common',
  'awm|dark camo': 'common',
  'm40|cursed fire': 'common',
  'm40|impale': 'common',
  'm40|smolder': 'common',
  'm110|tech shard': 'common',

  'berettas|royal rose': 'arcane',
  'desert eagle|vermilion': 'arcane',
  'desert eagle|fusion core': 'arcane',
  'desert eagle|venator': 'arcane',
  'val|orbit': 'arcane',

  'desert eagle|yakuza': 'arcane',
  'five-seven|poison': 'arcane',
  'five-seven|venom': 'arcane',
  'g22|twilight': 'arcane',
  'g22|impulse': 'arcane',
  'g22|frozen': 'arcane',
  'g22|nest': 'arcane',
  'p350|impact': 'arcane',
  'p350|forest spirit': 'arcane',
  'tec-9|glitch': 'arcane',
  'usp|hologram': 'arcane',
  'usp|mirage menace': 'arcane',
  'usp|geometric': 'arcane',
  'akimbo uzi|fire horse': 'arcane',
  'akimbo uzi|ravage': 'arcane',
  'akimbo uzi|overdrive red': 'arcane',
  'mac10|argo': 'arcane',
  'mp5|gorgon': 'arcane',
  'mp7|r1na': 'arcane',
  'mp7|blizzard': 'arcane',
  'p90|hologram': 'arcane',
  'p90|nebula': 'arcane',
  'p90|samurai': 'arcane',
  'ump45|beast': 'arcane',
  'akr|la reina': 'arcane',
  'akr|orchid': 'arcane',
  'akr|genesis': 'arcane',
  'akr|vermilion': 'arcane',
  'akr|mirage menace': 'arcane',
  'akr|tag king': 'arcane',
  'akr|dragon': 'arcane',
  'akr|treasure hunter': 'arcane',
  'akr12|hanami': 'arcane',
  'akr12|emberbird': 'arcane',
  'akr12|riot': 'arcane',
  'famas|fury': 'arcane',
  'fn fal|phoenix risen': 'arcane',
  'm4|n-kai': 'arcane',
  'm4|sunset': 'arcane',
  'm4|pixel storm': 'arcane',
  'm4|samurai': 'arcane',
  'm4a1|treasure hunter': 'arcane',
  'm4a1|pawpaw': 'arcane',
  'm4a1|impact': 'arcane',
  'm4a1|sparkling gaze': 'arcane',
  'm4a1|ferocity': 'arcane',
  'm4a1|paladin': 'arcane',
  'm4a1|year of the tiger': 'arcane',
  'm4a1|bubblegum': 'arcane',
  'm16|raiva': 'arcane',
  'm16|sea glint': 'arcane',
  'm16|shogun stripes': 'arcane',
  'val|phantom pack': 'arcane',
  'val|widows weave': 'arcane',
  "val|widow's weave": 'arcane',
  'val|gilded gale': 'arcane',
  'fabm|boom': 'arcane',
  'm60|mecha': 'arcane',
  'sm1014|freezing gasp': 'arcane',
  'spas|glide': 'arcane',
  'awm|vampire': 'arcane',
  'awm|moonstone': 'arcane',
  'awm|ravage': 'arcane',
  'awm|spectral': 'arcane',
  'awm|hohei taisho': 'arcane',
  'awm|nebula': 'arcane',
  'awm|stickerbomb': 'arcane',
  'awm|boom': 'arcane',
  'awm|2 years red': 'arcane',
  'awm|genesis': 'arcane',
  'mallard|phantom pack': 'arcane',
  'm40|auric bloom': 'arcane',
  'm40|monster': 'arcane',
  'm110|celestial beast': 'arcane',

  'g22|relic': 'nameless',
  'fn fal|leather': 'nameless',
  'usp|genesis': 'nameless',
  'awm|sport v2': 'nameless',
  'awm|treasure hunter': 'nameless',
  'desert eagle|aureate': 'nameless',
  'mac10|ruby shadow': 'nameless',
  'dual daggers|harmony': 'nameless',

  'g22|inferno': 'uncommon',
  'g22|yellow line': 'uncommon',
  'g22|steel grip': 'uncommon',
  'usp|ray': 'uncommon',
  'usp|fiend': 'uncommon',
  'p350|skull': 'uncommon',
  'p350|nano': 'uncommon',
  'p350|rhino': 'uncommon',
  'berettas|verdict': 'uncommon',
  'desert eagle|blood': 'uncommon',
  'desert eagle|winner': 'uncommon',
  'five-seven|corrosion': 'uncommon',
  'tec-9|aurora': 'uncommon',
  'tec-9|ultimatum': 'uncommon',
  'mac10|cardboard': 'uncommon',
  'mp5|dusk': 'uncommon',
  'mp5|vector': 'uncommon',
  'mp5|silver plated': 'uncommon',
  'mp5|outrider': 'uncommon',
  'mp7|dawn': 'uncommon',
  'p90|radiation': 'uncommon',
  'p90|cold lead': 'uncommon',
  'ump45|pixel v2': 'uncommon',
  'ump45|peaceful dream': 'uncommon',
  'ump45|vhs': 'uncommon',
  'akr|worm': 'uncommon',
  'akr|scale': 'uncommon',
  'akr12|mechanic': 'uncommon',
  'akr12|aurora': 'uncommon',
  'akr12|spring': 'uncommon',
  'famas|gunsmoke': 'uncommon',
  'fn fal|suppressor': 'uncommon',
  'm4|powergame': 'uncommon',
  'm16|camouflage': 'uncommon',
  'm16|facet': 'uncommon',
  'fabm|mayhem': 'uncommon',
  'm60|copper': 'uncommon',
  'sm1014|facet': 'uncommon',
  'sm1014|quake': 'uncommon',
  'sm1014|tropic': 'uncommon',
  'spas|vesper haze': 'uncommon',
  'awm|elevation': 'uncommon',
  'mallard|paint scrawl': 'uncommon',
  'm40|pro': 'uncommon',
  'm110|pursuit': 'uncommon',

  'berettas|soul devourer': 'rare',
  'berettas|hybrid': 'rare',
  'berettas|construction sector': 'rare',
  'berettas|cascade': 'rare',
  'berettas|arctic camo': 'rare',

  'desert eagle|morgan': 'rare',
  'desert eagle|predator': 'rare',
  'desert eagle|red dragon': 'rare',
  'desert eagle|ace': 'rare',
  'desert eagle|infection': 'rare',
  'desert eagle|hunter': 'rare',
  'desert eagle|violet flame': 'rare',
  'desert eagle|wildflower': 'rare',

  'five-seven|tactical': 'rare',
  'five-seven|camo storm': 'rare',
  'five-seven|zone': 'rare',
  'five-seven|enforcer': 'rare',
  'five-seven|royal frost': 'rare',
  'five-seven|polymer': 'rare',
  'five-seven|flashing flame': 'rare',

  'g22|starfall': 'rare',
  'g22|white carbon': 'rare',
  'g22|carbon': 'rare',
  'g22|lion lord': 'rare',
  'g22|flock': 'rare',
  'g22|reindeer sweater': 'rare',

  'p350|oni': 'rare',
  'p350|autumn': 'rare',
  'p350|rally': 'rare',
  'p350|sandspirit': 'rare',
  'p350|ink spree': 'rare',
  'p350|silver wing': 'rare',

  'tec-9|reactor': 'rare',
  'tec-9|tropic': 'rare',
  'tec-9|royal frost': 'rare',
  'tec-9|needle': 'rare',
  'tec-9|splash': 'rare',
  'tec-9|verglas': 'rare',
  'tec-9|iris': 'rare',

  'usp|2 years': 'rare',
  'usp|purple camo': 'rare',
  'usp|hunter-02': 'rare',
  'usp|griffin': 'rare',
  'usp|ignite': 'rare',
  'usp|corrode': 'rare',
  'usp|suture': 'rare',

  'akimbo uzi|skull': 'rare',
  'akimbo uzi|streak': 'rare',

  'mac10|purple mist': 'rare',
  'mac10|noxious': 'rare',
  'mac10|arid': 'rare',
  'mac10|corrode': 'rare',

  'mp5|project z9': 'rare',
  'mp5|northern fury': 'rare',
  'mp5|4 years': 'rare',
  'mp5|space blaster': 'rare',
  'mp5|insanity': 'rare',
  'mp5|clouds': 'rare',

  'mp7|winter sport': 'rare',
  'mp7|banana': 'rare',
  'mp7|ridge': 'rare',
  'mp7|rebellion': 'rare',
  'mp7|magma trail': 'rare',

  'p90|purple mist': 'rare',
  'p9)__UTOPIA__");
        out.append(R"__UTOPIA__(0|unstoppable': 'rare',
  'p90|oracle': 'rare',
  'p90|foxfire': 'rare',
  'p90|horizon': 'rare',

  'ump45|shark': 'rare',
  'ump45|geometric': 'rare',
  'ump45|4 years': 'rare',
  'ump45|arid': 'rare',
  'ump45|heatwave': 'rare',
  'ump45|leviathan': 'rare',

  'akr|carbon': 'rare',
  'akr|nano': 'rare',
  'akr|evolution': 'rare',

  'akr12|pixel camouflage': 'rare',
  'akr12|flow': 'rare',
  'akr12|armored': 'rare',
  'akr12|transistor': 'rare',
  'akr12|shark': 'rare',

  'famas|hull': 'rare',
  'famas|handcraft': 'rare',
  'famas|stellar blitz': 'rare',
  'famas|snow storm': 'rare',
  'famas|oxide': 'rare',

  'fn fal|verglas': 'rare',
  'fn fal|charred wood': 'rare',
  'fn fal|pro': 'rare',
  'fn fal|splash': 'rare',

  'm4|pro': 'rare',
  'm4|demon': 'rare',
  'm4|minotaur': 'rare',
  'm4|furious sharpshooter': 'rare',
  'm4|kachi': 'rare',

  'm4a1|kitsune': 'rare',
  'm4a1|stainless': 'rare',
  'm4a1|pixel flakes': 'rare',

  'm16|needle': 'rare',
  'm16|sharpshooter': 'rare',
  'm16|mayhem': 'rare',

  'val|forge': 'rare',
  'val|joker': 'rare',
  'val|rosa mortal': 'rare',
  'val|vertex': 'rare',

  'fabm|reactor': 'rare',
  'fabm|flight': 'rare',
  'fabm|death herald': 'rare',
  'fabm|thief of the christmas': 'rare',
  'fabm|hercules': 'rare',
  'fabm|streak': 'rare',
  'fabm|fiend': 'rare',

  'm60|demonic fog': 'rare',
  'm60|ares': 'rare',
  'm60|quantum': 'rare',
  'm60|warp': 'rare',

  'sm1014|pathfinder': 'rare',
  'sm1014|arctic': 'rare',
  'sm1014|wave': 'rare',
  'sm1014|triton': 'rare',
  'sm1014|wasp': 'rare',
  'sm1014|falling leaves': 'rare',

  'spas|griffin': 'rare',
  'spas|unicorn': 'rare',
  'spas|eternal flow': 'rare',

  'awm|phoenix': 'rare',
  'awm|scratch': 'rare',
  'awm|polar night': 'rare',
  'awm|xenoguard': 'rare',

  'mallard|falling leaves': 'rare',

  'm40|beagle': 'rare',
  'm40|arctic': 'rare',
  'm40|stickerbomb': 'rare',
  'm40|grip': 'rare',
  'm40|wyvern': 'rare',
  'm40|daybreak': 'rare',

  'm110|cyber': 'rare',
  'm110|transition': 'rare',
  'm110|z-07 m.a.r.k.s.m.a.n.': 'rare',
  'm110|dark pact': 'rare',
  'm110|centipede': 'rare',

  'berettas|hexagon': 'epic',
  'berettas|lumos shard': 'epic',

  'desert eagle|dragon glass': 'epic',
  'desert eagle|piranha': 'epic',
  'desert eagle|dust devil': 'epic',
  'desert eagle|gambit': 'epic',


  'five-seven|wraith': 'epic',
  'five-seven|demonic fog': 'epic',
  'five-seven|ophidian': 'epic',
  'five-seven|toxic': 'epic',
  'five-seven|pink shot': 'epic',

  'g22|monster': 'epic',
  'g22|haunt': 'epic',
  'g22|briar': 'epic',

  'p350|neon': 'epic',
  'p350|4 years': 'epic',
  'p350|raider': 'epic',
  'p350|ooze': 'epic',

  'tec-9|splinter storm': 'epic',
  'tec-9|restless': 'epic',
  'tec-9|stickerbomb': 'epic',
  'tec-9|tie dye': 'epic',
  'tec-9|gangster': 'epic',
  'tec-9|night slayer': 'epic',
  'tec-9|gift wrap': 'epic',

  'usp|2 years red': 'epic',
  'usp|pisces': 'epic',
  'usp|stone cold': 'epic',
  'usp|digital burst': 'epic',
  'usp|ghosts': 'epic',
  'usp|celestial tiger': 'epic',

  'akimbo uzi|howling ghost': 'epic',
  'akimbo uzi|spray': 'epic',
  'akimbo uzi|zenith': 'epic',

  'mac10|wild rage': 'epic',
  'mac10|arcane surge': 'epic',
  'mac10|tempest': 'epic',

  'mp5|reactor': 'epic',
  'mp5|water gun': 'epic',
  'mp5|tiles': 'epic',
  'mp5|arcane surge': 'epic',

  'mp7|offroad': 'epic',
  'mp7|2 years': 'epic',
  'mp7|revival': 'epic',
  'mp7|palace': 'epic',
  'mp7|space blaster': 'epic',
  'mp7|festal wrap': 'epic',

  'p90|ghoul': 'epic',
  'p90|iron will': 'epic',
  'p90|z-50 f.u.j.i.n.': 'epic',
  'p90|clash': 'epic',

  'ump45|cyberpunk': 'epic',
  'ump45|cerberus': 'epic',
  'ump45|gas': 'epic',
  'ump45|white carbon': 'epic',
  'ump45|spirit': 'epic',
  'ump45|warchief': 'epic',
  'ump45|industrial': 'epic',
  'ump45|smelter': 'epic',

  'akr|sport': 'epic',
  'akr|night fury': 'epic',
  'akr|steel grip': 'epic',
  'akr|icewing': 'epic',

  'akr12|carbon': 'epic',
  'akr12|steam beast': 'epic',
  'akr12|carving': 'epic',
  'akr12|cold-hearted': 'epic',
  'akr12|ice storm': 'epic',

  'famas|beagle': 'epic',
  'famas|autumn': 'epic',
  'famas|anger': 'epic',
  'famas|raider': 'epic',

  'fn fal|tactical': 'epic',
  'fn fal|christmas symbol': 'epic',
  'fn fal|basilisk': 'epic',
  'fn fal|dusk tide': 'epic',

  'm4|predator': 'epic',
  'm4|grand prix': 'epic',
  'm4|r.o.n.i.n. mk56': 'epic',
  'm4|flock': 'epic',
  'm4|flex': 'epic',
  'm4|bullets and roses': 'epic',
  'm4|retro film': 'epic',

  'm4a1|sour': 'epic',
  'm4a1|serpent': 'epic',
  'm4a1|tempest': 'epic',

  'm16|retro arcade': 'epic',
  'm16|bigfoot': 'epic',
  'm16|wraithwood': 'epic',
  'm16|challenger': 'epic',
  'm16|accuracy': 'epic',

  'val|night city': 'epic',

  'fabm|parrot': 'epic',
  'fabm|tindalos': 'epic',
  'fabm|undertow': 'epic',

  'm60|y-20 r.a.i.j.i.n.': 'epic',
  'm60|y-20 raijin': 'epic',
  'm60|steam beast': 'epic',
  'm60|spaceware': 'epic',
  'm60|fatal': 'epic',
  'm60|flex': 'epic',
  'm60|horror': 'epic',

  'sm1014|serpent': 'epic',
  'sm1014|piranha': 'epic',

  'spas|zeus': 'epic',
  'spas|raider': 'epic',
  'spas|vibe': 'epic',
  'spas|tensai': 'epic',

  'awm|poseidon': 'epic',
  'awm|cold-blooded': 'epic',
  'awm|kings': 'epic',
  'awm|sylvan': 'epic',

  'mallard|wild west': 'epic',

  'm40|quake': 'epic',
  'm40|winter track': 'epic',
  'm40|thief of the christmas': 'epic',
  'm40|venom shade': 'epic',
  'm40|disguise': 'epic',
  'm40|skyfall': 'epic',
  'm40|white ash': 'epic',

  'm110|flow': 'epic',
  'm110|stickerbomb': 'epic',
  'm110|themis': 'epic',
  'm110|reach keeper': 'epic',
  'm110|grid': 'epic',

  'berettas|blazing maw': 'legendary',
  'berettas|damascus': 'legendary',

  'desert eagle|orochi': 'legendary',
  'desert eagle|eclipse': 'legendary',
  'desert eagle|blossom': 'legendary',

  'five-seven|octopus': 'legendary',
  'five-seven|hellspawn': 'legendary',
  'five-seven|rush': 'legendary',
  'five-seven|vines': 'legendary',

  'g22|frost wyrm': 'legendary',
  'g22|casual': 'legendary',
  'g22|flor de muertos': 'legendary',

  'p350|radiation': 'legendary',
  'p350|blizzard': 'legendary',
  'p350|tag king': 'legendary',
  'p350|festal wrap': 'legendary',
  'p350|gearshift': 'legendary',
  'p350|emberbird': 'legendary',

  'tec-9|fable': 'legendary',
  'tec-9|necromancer': 'legendary',
  'tec-9|disguise': 'legendary',
  'tec-9|blossom': 'legendary',

  'usp|chameleon': 'legendary',
  'usp|stickerbomb': 'legendary',
  'usp|rainforest': 'legendary',
  'usp|horror': 'legendary',

  'akimbo uzi|toco': 'legendary',
  'akimbo uzi|yokai': 'legendary',

  'mac10|constellations': 'legendary',
  'mac10|fatal combo': 'legendary',
  'mac10|melt away': 'legendary',
  'mac10|shogun stripes': 'legendary',

  'mp5|zone': 'legendary',
  'mp5|blueprint': 'legendary',

  'mp7|arcade': 'legendary',
  'mp7|2 years red': 'legendary',
  'mp7|lich': 'legendary',
  'mp7|graffiti': 'legendary',
  'mp7|stickerbomb': 'legendary',
  'mp7|fright': 'legendary',

  'p90|r.o.n.i.n. mk9': 'legendary',
  'p90|oops': 'legendary',
  'p90|dragon flame': 'legendary',
  'p90|revenant': 'legendary',
  'p90|fusion core': 'legendary',
  'p90|noir': 'legendary',

  'ump45|winged': 'legendary',
  'ump45|luminous': 'legendary',

  'akr|necromancer': 'legendary',
  'akr|2 years red': 'legendary',
  'akr|fabric storm': 'legendary',
  'akr|scylla': 'legendary',
  'akr|digital burst': 'legendary',
  'akr|sketch': 'legendary',

  'akr12|railgun': 'legendary',
  'akr12|geometric': 'legendary',
  'akr12|4 years': 'legendary',
  'akr12|ashbringer': 'legendary',
  'akr12|haunt': 'legendary',
  'akr12|mimicry': 'legendary',
  'akr12|kensei': 'legendary',

  'famas|monster': 'legendary',
  'famas|christmas symbol': 'legendary',
  'famas|feral': 'legendary',
  'famas|ritual': 'legendary',

  'fn fal|scaleskitter': 'legendary',
  'fn fal|astral rift': 'legendary',
  'fn fal|empyrean': 'legendary',

  'm4|necromancer': 'legendary',
  'm4|lizard': 'legendary',
  'm4|)__UTOPIA__");
        out.append(R"__UTOPIA__(night wolf': 'legendary',
  'm4|revival': 'legendary',
  'm4|ironclad': 'legendary',

  'm4a1|k.i.n.g v7.03': 'legendary',
  'm4a1|k.i.n.g. v7.03': 'legendary',
  'm4a1|immortal': 'legendary',
  'm4a1|mermaid': 'legendary',
  'm4a1|overdrive': 'legendary',

  'm16|winged': 'legendary',
  'm16|iron will': 'legendary',
  'm16|4 years': 'legendary',
  'm16|triumphant': 'legendary',
  'm16|muraena': 'legendary',
  'm16|dust devil': 'legendary',
  'm16|naga': 'legendary',

  'val|oil sheen': 'legendary',
  'val|solstice': 'legendary',
  'val|ronin': 'legendary',

  'fabm|cranium': 'legendary',
  'fabm|gangster': 'legendary',

  'm60|grunge': 'legendary',

  'sm1014|necromancer': 'legendary',
  'sm1014|fatal combo': 'legendary',
  'sm1014|penguin patrol': 'legendary',

  'spas|octopus': 'legendary',
  'spas|taint': 'legendary',
  'spas|dangerous': 'legendary',

  'awm|sport': 'legendary',
  'awm|gear': 'legendary',
  'awm|winter sport': 'legendary',
  'awm|dragon': 'legendary',
  'awm|festal wrap': 'legendary',

  'mallard|ascend': 'legendary',
  'mallard|snake scales': 'legendary',

  'm40|constellations': 'legendary',
  'm40|northern lights': 'legendary',

  'm110|year of the tiger': 'legendary',
  'm110|harbinger': 'legendary'
};

let RARITY_OVERRIDES_BY_NAME_NORMALIZED = null;

function getRarityOverridesByNameNormalized() {
  if (RARITY_OVERRIDES_BY_NAME_NORMALIZED) return RARITY_OVERRIDES_BY_NAME_NORMALIZED;
  const out = {};
  for (const [k, v] of Object.entries(RARITY_OVERRIDES_BY_NAME)) {
    const nk = normalizeRarityNameKey(k);
    if (nk) out[nk] = v;
  }
  RARITY_OVERRIDES_BY_NAME_NORMALIZED = out;
  return out;
}

function normalizeRarityNameKey(name) {
  const s = String(name || '')
    .toLowerCase()
    .replace(/[«»"']/g, '')
    .replace(/[–—-]/g, ' ')
    .replace(/\s*\|\s*/g, '|')
    .replace(/_/g, ' ')
    .replace(/\s+/g, ' ')
    .trim();
  if (!s) return '';
  if (!s.includes('|')) return s;

  const parts = s.split('|').map(p => p.trim());
  const weapon = parts[0] || '';
  const skin = parts.slice(1).join('|').trim();

  const weaponAliases = {
    'desert eagle': 'deagle',
    'deagle': 'deagle',
    'berettas': 'berettas',
    'dual berettas': 'berettas',
    'five seven': 'five-seven',
    'five-seven': 'five-seven',
    'five sevenn': 'five-seven',
    'five seven n': 'five-seven',
    'tec9': 'tec-9',
    'tec-9': 'tec-9',
    'tec 9': 'tec-9',
    'glock 18': 'g22',
    'glock18': 'g22',
    'g22': 'g22',
    'ump 45': 'ump45',
    'ump45': 'ump45',
    'mac 10': 'mac10',
    'mac10': 'mac10',
    'ak r12': 'akr12',
    'akr 12': 'akr12',
    'akr12': 'akr12'
  };

  const normalizedWeapon = weaponAliases[weapon] || weapon;
  return `${normalizedWeapon}|${skin}`.trim();
}

function rarityFromNameOverrides(key) {
  const base = String(key || '').trim().toLowerCase();
  if (!base) return '';
  const map = getRarityOverridesByNameNormalized();
  const direct = map[base];
  if (direct) return direct;

  if (!base.includes('|')) return '';
  const [weaponRaw, ...skinParts] = base.split('|');
  const weapon = String(weaponRaw || '').trim();
  const skinRaw = skinParts.join('|').trim();
  if (!weapon || !skinRaw) return '';

  const variants = new Set();
  variants.add(`${weapon}|${skinRaw}`);

  const skinNoCamouflage = skinRaw
    .replace(/\s+camouflage\b/g, '')
    .replace(/\s+camo\b/g, '')
    .replace(/\s+/g, ' ')
    .trim();
  if (skinNoCamouflage && skinNoCamouflage !== skinRaw) variants.add(`${weapon}|${skinNoCamouflage}`);

  const hasCamouflageWord = /\bcamouflage\b|\bcamo\b/.test(skinRaw);
  if (!hasCamouflageWord) {
    variants.add(`${weapon}|${skinRaw} camouflage`);
    variants.add(`${weapon}|${skinRaw} camo`);
  }

  if (skinRaw === 'pixel') variants.add(`${weapon}|pixel camouflage`);
  if (skinRaw === 'pixel camouflage') variants.add(`${weapon}|pixel`);

  for (const v of variants) {
    const hit = map[v];
    if (hit) return hit;
  }
  return '';
}

function getDisplayName(item) {
  const key = String(item?.id ?? '').trim().toUpperCase();
  return DISPLAY_NAME_OVERRIDES_BY_ID[key] || String(item?.name ?? '');
}

function selectCategory(cat) {
  const grid = document.getElementById('cardsGrid');
  if (grid) state.scrollPositions[state.view] = grid.scrollTop;

  state.currentCategory = cat;
  state.view = 'skins';


  if (SKIN_DATABASE[cat]) {
    state.skinsRaw = SKIN_DATABASE[cat];
    state.skins = [];
  } else {
    state.skinsRaw = null;
    state.skins = [];
  }

  renderCards();
  requestSkins();
}

function selectSourceWeapon(sig, addr) {
  state.sourceWeaponSig = sig;
  state.selectedAddress = (typeof addr === 'number' && addr > 0) ? addr : null;
  state.view = 'categories';
  renderCards();
  requestSkins();

  if (!state.selectedAddress) {
    sendNativeMessage(JSON.stringify({
      command: 'getInstances',
      signature: state.sourceWeaponSig
    }));
  }
}

function goBack() {
  const grid = document.getElementById('cardsGrid');
  if (grid) state.scrollPositions[state.view] = 0; 

  if (state.view === 'skins') {
    state.view = 'categories';
  } else if (state.view === 'categories') {
    state.view = 'replaceable';
  } else {
    state.view = 'main';
  }


  renderCards();

  setTimeout(() => {
    const gridAfter = document.getElementById('cardsGrid');
    if (gridAfter && state.scrollPositions[state.view]) {
      gridAfter.scrollTop = state.scrollPositions[state.view];
    }
  }, 10);

  requestSkins();
}

function openAddSkins() {
  state.view = 'replaceable';
  state.query = ''; 
  const searchInput = document.getElementById('searchInput');
  if (searchInput) searchInput.value = '';

  renderCards();
  requestSkins();
}


function requestSkins() {
  if (state.tab !== 'inventory') return;

  const now = Date.now();
  if (!requestSkins._lastAt) requestSkins._lastAt = 0;
  if (now - requestSkins._lastAt < 400) return;
  requestSkins._lastAt = now;

  if (state.view !== 'main') {
    sendNativeMessage('getActiveSkins');
    return;
  }
  sendNativeMessage('getSkins');
  sendNativeMessage('getActiveSkins');
}


function requestConfigs() {
  sendNativeMessage('getConfigs');
}


function rarityClass(rarity) {
  const r = String(rarity || '').toLowerCase();
  if (r.includes('contraband')) return 'rarity-contraband';
  if (r.includes('legend')) return 'rarity-legendary';
  if (r.includes('class')) return 'rarity-classified';
  if (r.includes('restrict')) return 'rarity-restricted';
  if (r.includes('rare')) return 'rarity-rare';
  if (r.includes('uncommon')) return 'rarity-uncommon';
  if (r.includes('common')) return 'rarity-common';
  return 'rarity-default';
}

function parseWeaponAndSkin(fullName) {
  const raw = String(fullName || '').trim();
  if (!raw) return { weapon: '', skin: '' };

  if (raw.includes('|')) {
    const parts = raw.split('|');
    return {
      weapon: parts[0].trim(),
      skin: parts[1].trim()
    };
  }

  const firstToken = raw.match(/^([A-Z0-9-]{2,})\s+(.+)$/);
  if (firstToken) {
    return { weapon: firstToken[1], skin: firstToken[2] };
  }

  const multiWeapons = [
    'Desert Eagle',
    'Dual Berettas',
    'Five-SeveN',
    'Glock-18',
    'P90',
    'UMP 45'
  ];

  for (const w of multiWeapons) {
    if (raw.toLowerCase().startsWith(w.toLowerCase() + ' ')) {
      return { weapon: w, skin: raw.slice(w.length).trim() };
    }
  }

  const parts = raw.split(/\s+/);
  if (parts.len)__UTOPIA__");
        out.append(R"__UTOPIA__(gth >= 2) return { weapon: parts[0], skin: parts.slice(1).join(' ') };
  return { weapon: raw, skin: '' };
}

function tierFromName(name) {
  const n = String(name || '').toLowerCase();

  const rules = [
    { re: /\bm16\s+acid\s+carbon\b/i, tier: 'common' },
    { re: /\bm60\s+turret\b/i, tier: 'common' },
    { re: /\bp90\s+jungle\b/i, tier: 'common' },

    { re: /\bfn\s*fal\s+acid\s+carbon\b/i, tier: 'uncommon' },
    { re: /\bfnfal\s+acid\s+carbon\b/i, tier: 'uncommon' },
    { re: /\bfabm\s+vein\b/i, tier: 'uncommon' },
    { re: /\busp\s+fiend\b/i, tier: 'uncommon' },

    { re: /\bcursed\s+fire\b/i, tier: 'mythic' },
    { re: /\bimpale\b/i, tier: 'epic' },

    { re: /\bblaster\b/i, tier: 'rare' },
    { re: /\bbolt\b/i, tier: 'rare' },
    { re: /\bglory\b/i, tier: 'rare' },
    { re: /\bscale\b/i, tier: 'rare' },
    { re: /\bvein\b/i, tier: 'rare' },

    { re: /\bacid\s+carbon\b/i, tier: 'common' },
    { re: /\bjungle\b/i, tier: 'common' },
    { re: /\bfiend\b/i, tier: 'uncommon' }
  ];

  for (const r of rules) {
    if (r.re.test(n)) return r.tier;
  }

  return 'default';
}

function tierClass(item) {
  const rawRarity = String(item?.rarity || '').trim().toLowerCase();
  const normalized = rawRarity;
  let tier = '';

  if (!normalized) {
    const sigKey = String(item?.signature || item?.id || '').trim().toUpperCase();
    const fromMap = String(RARITY_OVERRIDES_BY_SIGNATURE[sigKey] || '').trim().toLowerCase();
    if (fromMap) {
      if (fromMap.includes('arcane') || fromMap.includes('аркан')) tier = 'arcane';
      else if (fromMap.includes('legendary') || fromMap.includes('леген')) tier = 'legendary';
      else if (fromMap.includes('epic') || fromMap.includes('эпич')) tier = 'epic';
      else if (fromMap.includes('rare') || fromMap.includes('редк')) tier = 'rare';
      else if (fromMap.includes('uncommon') || fromMap.includes('необыч') || fromMap.includes('юнком')) tier = 'uncommon';
      else if (fromMap.includes('common') || fromMap.includes('обыч')) tier = 'common';
    }
  }

  if (!tier && !normalized) {
    const displayName = getDisplayName(item);
    const nameForKey = String(displayName || '').includes('|')
      ? displayName
      : `${String(item?.category || '').trim()} | ${displayName}`;
    const key = normalizeRarityNameKey(nameForKey);
    const fromName = String(rarityFromNameOverrides(key) || '').trim().toLowerCase();
    if (fromName) {
      if (fromName.includes('arcane') || fromName.includes('аркан')) tier = 'arcane';
      else if (fromName.includes('legendary') || fromName.includes('леген')) tier = 'legendary';
      else if (fromName.includes('epic') || fromName.includes('эпич')) tier = 'epic';
      else if (fromName.includes('rare') || fromName.includes('редк')) tier = 'rare';
      else if (fromName.includes('uncommon') || fromName.includes('необыч') || fromName.includes('юнком')) tier = 'uncommon';
      else if (fromName.includes('common') || fromName.includes('обыч')) tier = 'common';
      else if (fromName.includes('nameless') || fromName.includes('default') || fromName.includes('безым')) tier = 'default';
    }
  }

  if (normalized) {
    if (normalized.includes('arcane') || normalized.includes('аркан')) tier = 'arcane';
    else if (normalized.includes('legendary') || normalized.includes('леген')) tier = 'legendary';
    else if (normalized.includes('epic') || normalized.includes('эпич')) tier = 'epic';
    else if (normalized.includes('rare') || normalized.includes('редк')) tier = 'rare';
    else if (normalized.includes('uncommon') || normalized.includes('необыч') || normalized.includes('юнком')) tier = 'uncommon';
    else if (normalized.includes('common') || normalized.includes('обыч')) tier = 'common';
    else if (normalized.includes('nameless') || normalized.includes('default') || normalized.includes('безым')) tier = 'default';
  }

  if (!tier || tier === 'default') {

    const guess = tierFromName(item?.name);
    if (guess === 'common') tier = 'common';
    else if (guess === 'uncommon') tier = 'uncommon';
    else if (guess === 'rare') tier = 'rare';
    else if (guess === 'epic') tier = 'epic';
    else if (guess === 'mythic') tier = 'arcane';
  }

  if (!tier) {
    const cat = String(item?.category || '').trim().toLowerCase();
    if (cat === 'knifes' || cat === 'gloves') {
      tier = 'arcane';
    }
  }


  if (tier === 'common') return 'tier-common';
  if (tier === 'uncommon') return 'tier-uncommon';
  if (tier === 'rare') return 'tier-rare';
  if (tier === 'epic') return 'tier-epic';
  if (tier === 'legendary') return 'tier-legendary';
  if (tier === 'arcane') return 'tier-arcane';
  if (tier === 'default') return 'tier-default';
  return 'tier-default';
}

const IMAGE_CANDIDATES_CACHE = new Map();

function getImageCandidates(name) {
  const cacheKey = String(name || '').trim();
  if (cacheKey && IMAGE_CANDIDATES_CACHE.has(cacheKey)) {
    return IMAGE_CANDIDATES_CACHE.get(cacheKey);
  }

  const safe = String(name || '').trim();
  if (!safe) return [];

  const baseDir = 'skins/';
  const out = [];

  const primary = getLocalPngIcon(safe);
  if (primary) out.push(primary);

  const split = parseWeaponAndSkin(safe);
  let w = String(split.weapon || '').trim();
  let s = String(split.skin || '').trim();
  const wLower = w.toLowerCase();

  if (wLower === 'gloves' || safe.toLowerCase().startsWith('gloves')) {
    const skinLower = String(s || safe).toLowerCase();
    const skinName = skinLower
      .replace(/^gloves\s*\|\s*/i, '')
      .replace(/^gloves\s+/i, '')
      .trim();
    if (skinName) {
      const gloveVariants = Array.from(new Set([
        skinName,
        skinName.replace(/\s+/g, ' '),
        skinName.replace(/\s+/g, ' ').trim(),
        skinName.replace(/_/g, ' ').trim(),
        skinName.replace(/-/g, ' ').trim(),
        skinName === 'year of tiger' ? 'year of the tiger' : '',
        skinName === 'year of the tiger' ? 'year of tiger' : '',
        skinName === 'pun' ? 'punk' : '',
        skinName === 'punk' ? 'pun' : '',
        skinName === 'thug' ? 'thung' : '',
        skinName === 'thung' ? 'thug' : '',
        skinName === 'flicker' ? 'fkicker' : '',
        skinName === 'fkicker' ? 'flicker' : '',
        skinName === 'acid veil' ? 'acid' : '',
        skinName === 'acid veil' ? 'mortal veil' : '',
        skinName === 'fireborn 1' ? 'templar' : '',
        skinName === 'fireborn 2' ? 'x-ray' : '',
        skinName === 'fireborn 3' ? 'onyx' : '',
        skinName === 'fireborn 4' ? 'tan hide' : '',
        skinName === 'fireborn 5' ? 'dragon scale' : '',
        skinName === 'fireborn 6' ? 'royal rose' : ''
      ].filter(Boolean)));

      for (const v of gloveVariants) {
        out.push(`${baseDir}gloves ${v}.png`);
        out.push(`${baseDir}gloves ${v}.webp`);
      }
    }
    out.push(`${baseDir}gloves.png`);
  }

  if (wLower === 'five-seven' || wLower === 'five seven' || wLower === 'five-seven' || wLower === 'fiveseven') w = 'Five-Seven';
  else if (wLower === 'tec-9' || wLower === 'tec9' || wLower === 'tec 9') w = 'TEC-9';
  else if (wLower === 'akimbo uzi') w = 'Akimbo_Uzi';

  if (wLower === 'deagle' || wLower === 'desert eagle') w = 'Desert_Eagle';
  else if (wLower === 'ump 45') w = 'UMP45';
  else if (wLower === 'fn fal' || wLower === 'fnfal') w = 'FN_FAL';
  else if (wLower === 'akr 12') w = 'AKR12';
  else if (wLower === 'fabm') w = 'FabM';
  else if (wLower === 'm9 bayonet') w = 'M9_Bayonet';
  else if (wLower === 'jkommando') w = 'jKommando';

  if (wLower.includes('m110') && (s.toLowerCase().includes('year of tiger') || s.toLowerCase().includes('year_of_tiger'))) {
    return [encodeURI(baseDir + '_________M110__Year_Of_The_Tiger_.png')];
  }

  if (wLower.includes('m4a1') && (s.toLowerCase().includes('year of tiger') || s.toLowerCase().includes('year_of_tiger'))) {
    return [encodeURI(baseDir + '_________M4A1__Year_Of_The_Tiger_.png')];
  }

  if (wLower.includes('m4a1') && (s.toLowerCase().includes('k.i.n.g') || s.toLowerCase().includes('king'))) {
    return [encodeURI(baseDir + '_________M4A1__K.I.N.G._v7.03_.png')];
  }

  if (wLower === 'karambit' && (s.toLowerCase().includes('year of tiger') || s.toLowerCase().includes('year_of_tiger') || s.toLowerCase().includes('year of the tiger') || s.toLowerCase().includes('year_of_the_tiger'))) {
    return [encodeURI(baseDir + '_________Karambit__Year_Of_The_Tiger_.png')];
  }

  if (wLower === 'karambit' && (s.toLowerCase().includes("widow") || s.toLowerCase().includes('widows'))) {
    return [encodeURI(baseDir + "_________Karambit__Widow's_Weave_.png")];
  }

  if (wLower === 'karambit' && s.toLowerCase().includes('hologram')) {
    return [encodeURI(baseDir + 'Превью_—_Karambit__Hologram_.png')];
  }

  if (wLower === 'fang' && (s.toLowerCase().includes('ice storm') || s.toLowerCase().includes('ice_storm'))) {
    return [encodeURI(baseDir + 'Превью_—_Fang__Ice_Storm_.png')];
  }

  if (wLower === 'kukri' && (s.toLowerCase().includes('pixel glass') || s.toLowerCase().includes('pixel_glass'))) {
    return [encodeURI(baseDir + 'Превью_—_Kukri__Pixel_Glass_.png')];
  }

  if (wLower === 'kunai' && (s.toLowerCase().includes('fire horse') || s.toLowerCase().includes('fire_horse'))) {
    return [encodeURI(baseDir + 'Превью_—_Kunai__Fire_Horse_.png')];
  }

  if (wLower === 'mantis' && s.toLowerCase().includes('glacier')) {
    return [encodeURI(baseDir + 'Превью_—_Mantis__Glacier_.png')];
  }

  if (wLower === 'tanto' && (s.toLowerCase().includes('year of tiger') || s.toLowerCase().includes('year_of_tiger') || s.toLowerCase().includes('year of the tiger') || s.toLowerCase().includes('year_of_the_tiger'))) {
    return [encodeURI(baseDir + '_________Tanto__Year_Of_The_Tiger_.png')];
  }

  if (wLower === 'stiletto' && s.toLowerCase().includes('empyrean')) {
    return [encodeURI(baseDir + 'Превью_—_Stiletto__Empyrean_.png')];
  }

  if (wLower === 'm4' && (s.toLowerCase().includes('ronin') || s.toLowerCase().includes('r.o.n.i.n'))) {
    return [encodeURI(baseDir + '_________M4__R.O.N.I.N._mk56_.png')];
  }

  if (wLower === 'm4' && s.toLowerCase().includes('demon')) {
    return [encodeURI(baseDir + '_________M4__Demon_.png')];
  }

  if (wLower === 'val' && (s.toLowerCase().includes("widow") || s.toLowerCase().includes('widows'))) {
    return [encodeURI(baseDir + "_________VAL__Widow's_Weave_.png")];
  }

  if (wLower === 'val' && s.toLowerCase().includes('orbit')) {
    return [encodeURI(baseDir + 'val orbit.png')];
  }


  if (wLower === 'famas' && s.toLowerCase().includes('snow storm')) {
    return [encodeURI(baseDir + 'Превью_—_FAMAS__Snow_Storm_.png')];
  }

  if (wLower === 'famas' && (s.toLowerCase().includes('christmas symbol') || s.toLowerCase().includes('christmas'))) {
    return [encodeURI(baseDir + 'Превью_—_FAMAS__Christmas_Symbol_.png')];
  }

  if (wLower === 'p90' && (s.toLowerCase().includes('ronin') || s.toLowerCase().includes('r.o.n.i.n'))) {
    return [encodeURI(baseDir + '_________P90__R.O.N.I.N._mk9_.png')];
  }

  if (wLower === 'p90' && (s.toLowerCase().includes('f.u.j.i.n') || s.toLowerCase().includes('fujin'))) {
    return [encodeURI(baseDir + '_________P90__Z-50_F.U.J.I.N._.png')];
  }

  if (wLower.includes('akr12') && s.toLowerCase().includes('pixel camouflage')) {
    return [encodeURI(baseDir + '_________AKR12__Pixel_Camouflage_.png')];
  }
  if (wLower.includes('akr12') && s.toLowerCase().includes('steam beast')) {
    return [encodeURI(baseDir + '_________AKR12__Steam_Beast_.png')];
  }

  const wBase = w.replace(/\s+/g, '_');
  const weaponVariants = Array.from(new Set([
    wBase,
    wBase.replace(/-/g, ''),
    wBase.replace(/_/g, '-'),
    wBase.replace(/_/g, '-').replace(/-/g, '')
  ].filter(Boolean)));
  const normalizeSkin = (x) => String(x || '')
    .replace(/[«»"'`’]/g, '')
    .replace(/[|()\[\].,:]/g, '')
    .replace(/\s+/g, '_')
    .trim();

  const sSafe = normalizeSkin(s);
  const sSafeDashToUnderscore = sSafe.replace(/-/g, '_');
  const sSafeUnderscoreToDash = sSafe.replace(/_/g, '-');
  const skinVariants = Array.from(new Set([sSafe, sSafeDashToUnderscore, sSafeUnderscoreToDash].filter(Boolean)));

  if (String(sSafe || '').trim().toLowerCase() === 'yellow') {
    skinVariants.push('Line');
    skinVariants.push('Yellow_Line');
    skinVariants.push('YellowLine');
  }

  if (String(sSafe || '').trim().toLowerCase() === 'y-20_raijin') {
    skinVariants.push('Y-20_R.A.I.J.I.N.');
  }

  if (weaponVariants.length && skinVariants.length && skinVariants[0] !== 'Default') {
    for (const wv of weaponVariants) {
      for (const sv of skinVariants) {
        const baseWithUnderscore = `${baseDir}_________${wv}__${sv}_`;
        const baseNoUnderscore = `${baseDir}_________${wv}__${sv}`;

        out.push(`${baseWithUnderscore}-Photoroom(1).png`);
        out.push(`${baseWithUnderscore}-Photoroom.png`);
        out.push(`${baseWithUnderscore}.png`);
        out.push(`${baseWithUnderscore}-Photoroom(1).webp`);
        out.push(`${baseWithUnderscore}-Photoroom.webp`);
        out.push(`${baseWithUnderscore}.webp`);

        out.push(`${baseNoUnderscore}-Photoroom(1).png`);
        out.push(`${baseNoUnderscore}-Photoroom.png`);
        out.push(`${baseNoUnderscore}.png`);
        out.push(`${baseNoUnderscore}-Photoroom(1).webp`);
        out.push(`${baseNoUnderscore}-Photoroom.webp`);
        out.push(`${baseNoUnderscore}.webp`);
      }
    }
  }

  if (weaponVariants.length) {
    for (const wv of weaponVariants) {
      const base = `${baseDir}_________${wv}`;
      out.push(`${base}-Photoroom(1).png`);
      out.push(`${base}-Photoroom.png`);
      out.push(`${base}.png`);
      out.push(`${base}-Photoroom(1).webp`);
      out.push(`${base}-Photoroom.webp`);
      out.push(`${base}.webp`);
    }
  }

  const seen = new Set();
  const result = out
    .filter(u => u && !seen.has(u) && (seen.add(u), true))
    .map(u => encodeURI(u));

  if (cacheKey) IMAGE_CANDIDATES_CACHE.set(cacheKey, result);
  return result;
}

function cycleImgFallback(img) {
  try {
    if (!img) return;
    const raw = String(img.getAttribute('data-fallbacks') || '');
    if (!raw) return;
    const list = raw.split('||').filter(Boolean);
    const idx = Number(img.getAttribute('data-fallback-idx') || '0');)__UTOPIA__");
        out.append(R"__UTOPIA__(
    const nextIdx = idx + 1;
    img.setAttribute('data-fallback-idx', String(nextIdx));
    const next = list[nextIdx];
    if (next) {
      img.src = next;
    } else {
      img.onerror = null;
    }
  } catch (e) {
    try { img.onerror = null; } catch (_) { }
  }
}

function getLocalPngIcon(name) {
  const safe = String(name || '').trim();
  if (!safe) return '';

  const fullLower = safe.toLowerCase();
  const baseDir = 'skins/';

  if (fullLower === 'gloves') return baseDir + 'gloves.png';
  if (fullLower === 'm60') return baseDir + 'Превью_—_M60-Photoroom.png';
  if (fullLower === 'm60 | quantum') return baseDir + 'Превью_—_M60__Quantum_.png';
  if (fullLower === 'five-seven' || fullLower === 'five seven') return baseDir + 'FiveSeven.png';
  if (fullLower === 'tec-9' || fullLower === 'tec9') return baseDir + 'TEC9.png';
  if (fullLower === 'akimbo uzi') return baseDir + 'AkimboUzi.png';
  if (fullLower === 'knifes') return baseDir + '_________Knife-Photoroom.png';
  if (fullLower === 'butterfly | firestorm') return baseDir + '_________Butterfly__Fire_Storm_-Photoroom.png';

  const split = parseWeaponAndSkin(safe);
  let w = split.weapon.trim();
  let s = split.skin.trim();
  const wLower = w.toLowerCase();

  if (wLower === 'deagle' || wLower === 'desert eagle') w = 'Desert_Eagle';
  else if (wLower === 'ump 45') w = 'UMP45';
  else if (wLower === 'fn fal' || wLower === 'fnfal') w = 'FN_FAL';
  else if (wLower === 'akr 12') w = 'AKR12';
  else if (wLower === 'fabm') w = 'FabM';
  else if (wLower === 'm9 bayonet') w = 'M9_Bayonet';
  else if (wLower === 'jkommando') w = 'jKommando';

  const wSafe = w.replace(/\s+/g, '_').replace(/-/g, '');
  const sSafe = s.replace(/\s+/g, '_').replace(/[|()]/g, '');

  if (wSafe && sSafe && sSafe !== 'Default') {
    return baseDir + `_________` + wSafe + `__` + sSafe + `_-Photoroom.png`;
  }
  if (wSafe) {
    return baseDir + `_________` + wSafe + `-Photoroom.png`;
  }

  return '';
}

function cardTemplate(item) {
  const enabled = !!item.enabled || state.activeSkins.has(item.id);
  const stripClass = tierClass(item);
  const safeName = getDisplayName(item);
  const split = parseWeaponAndSkin(safeName);
  const title = split.weapon || safeName;
  const sub = split.skin || String(item.category || '');
  const candidates = getImageCandidates(safeName);
  if (String(item.imagePath || '').trim()) candidates.push(encodeURI(String(item.imagePath || '').trim()));
  const img = candidates[0] || '';

  return `
    <button class="card ${enabled ? 'is-active' : ''} ${stripClass}" type="button" 
            data-skin-id="${item.id}" data-name="${safeName.toLowerCase()}" data-category="${item.category || ''}">
      <div class="card-notch"></div>
      <div class="card-inner">
        <div class="card-art" aria-hidden="true">
          ${img ? `<img class="card-img lazy-img" src="${__UTOPIA_TRANSPARENT_GIF__}" data-src="${img}" data-fallbacks="${candidates.join('||')}" data-fallback-idx="0" alt="" loading="lazy" onerror="cycleImgFallback(this)" />` : `<div class="card-img-fallback"></div>`}
        </div>
        <div class="card-text">
          <div class="card-weapon">${title}</div>
          <div class="card-skin">${sub}</div>
        </div>
      </div>
    </button>
  `;
}

function tierSortRank(item) {
  const t = tierClass(item);
  if (t === 'tier-common') return 0;
  if (t === 'tier-uncommon') return 1;
  if (t === 'tier-rare') return 2;
  if (t === 'tier-epic') return 3;
  if (t === 'tier-legendary') return 4;
  if (t === 'tier-arcane') return 5;
  return 6; 
}

function replaceableTemplate(item) {
  const safeName = String(item.name || '');
  const pngCandidates = getImageCandidates(safeName);
  const pngImg = pngCandidates[0] || '';
  const localImg = getLocalIcon(safeName);
  const wikiImg = '';
  const rarityClassStr = rarityClass(item.rarity || '');
  const isUspFiend = safeName.toLowerCase().includes('usp | fiend') || safeName.toLowerCase().includes('usp fiend');
  const tierClassStr = isUspFiend ? 'tier-uncommon' : 'tier-common';
  const split = parseWeaponAndSkin(safeName);

  return `
    <button class="card action-card replaceable-card ${rarityClassStr} ${tierClassStr}" type="button" 
            data-source-sig="${item.signature}" data-address="${item.address || 0}" data-name="${safeName.toLowerCase()}">
      <div class="card-notch"></div>
      <div class="card-inner">
        <div class="card-art">
          <img class="card-img lazy-img" src="${__UTOPIA_TRANSPARENT_GIF__}" loading="lazy" data-src="${pngImg || localImg || wikiImg}" ${pngCandidates.length ? `data-fallbacks="${pngCandidates.join('||')}" data-fallback-idx="0"` : ''} alt="" onerror="${pngCandidates.length ? `cycleImgFallback(this)` : `this.style.display='none'`}" />
        </div>
        <div class="card-text">
          <div class="card-weapon">${split.weapon || safeName}</div>
          <div class="card-skin">${split.skin || 'Default'}</div>
        </div>
      </div>
    </button>
  `;
}

function categoryTemplate(cat) {
  const pngCandidates = getImageCandidates(cat);
  const pngImg = pngCandidates[0] || '';
  const localImg = getLocalIcon(cat);
  const wikiImg = '';

  return `
    <button class="card action-card category-card category-tier" type="button" data-category="${cat}" data-name="${cat.toLowerCase()}">
      <div class="card-notch"></div>
      <div class="card-inner">
        <div class="card-art">
          <img class="card-img lazy-img" src="${__UTOPIA_TRANSPARENT_GIF__}" loading="lazy" data-src="${pngImg || localImg || wikiImg}" ${pngCandidates.length ? `data-fallbacks="${pngCandidates.join('||')}" data-fallback-idx="0"` : ''} alt="" onerror="${pngCandidates.length ? `cycleImgFallback(this)` : `this.style.display='none'`}" />
        </div>
        <div class="card-text">
          <div class="card-weapon">Category</div>
          <div class="card-skin">${cat}</div>
        </div>
      </div>
    </button>
  `;
}

function actionCardTemplate(type) {
  const isAdd = type === 'add';
  const icon = isAdd
    ? `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 5v14"/><path d="M5 12h14"/></svg>`
    : `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="m15 18-6-6 6-6"/></svg>`;

  return `
    <button class="card action-card ${isAdd ? 'add-card' : 'back-card'}" type="button" data-action="${isAdd ? 'add' : 'back'}">
      <div class="card-inner">
        <div class="thumb-icon">${icon}</div>
      </div>
    </button>
  `;
}

let _renderToken = 0;

function renderCardsChunked(grid, prefixHtml, items, templateFn, chunkSize = 24) {
  const token = ++_renderToken;
  let idx = 0;

  grid.innerHTML = prefixHtml;
  setupLazyImages();

  function step() {
    if (token !== _renderToken) return; 

    const end = Math.min(idx + chunkSize, items.length);
    let buf = '';
    for (let i = idx; i < end; i++) {
      buf += templateFn(items[i]);
    }
    if (buf) grid.insertAdjacentHTML('beforeend', buf);
    setupLazyImages();
    idx = end;

    if (idx < items.length) {
      requestAnimationFrame(step);
    } else {
      requestAnimationFrame(() => grid.classList.remove('is-updating'));
    }
  }

  requestAnimationFrame(step);
}

function renderCards() {
  const grid = document.getElementById('cardsGrid');
  if (!grid) return;

  const q = document.getElementById('searchInput')?.value.toLowerCase() || )__UTOPIA__");
        out.append(R"__UTOPIA__('';

  grid.classList.add('is-updating');

  try {
    let html = '';

    if (state.tab === 'inventory') {
      if (state.view === 'main') {
        const skins = Array.isArray(state.inventorySkins) ? state.inventorySkins : [];
        let mappedSkins = '';

        if (skins.length === 0) {
        }

        try {
          const list = skins
            .filter(s => !q || getDisplayName(s).toLowerCase().includes(q))
            .slice()
            .sort((a, b) => {
              const ra = tierSortRank(a);
              const rb = tierSortRank(b);
              if (ra !== rb) return ra - rb;
              return getDisplayName(a).localeCompare(getDisplayName(b));
            });
          mappedSkins = list.map(cardTemplate).join('');
        } catch (e) {
        }
        html = mappedSkins + actionCardTemplate('add');

      } else if (state.view === 'replaceable') {
        const list = state.replaceableWeapons.filter(w => !q || w.name.toLowerCase().includes(q));
        html = actionCardTemplate('back') + (list.length ? list.map(replaceableTemplate).join('') : `
          <div class="card action-card empty-card" style="grid-column: span 2;">
            <div class="card-inner">
               <div class="card-row" style="flex-direction:column; gap:10px;">
                  <div class="card-title" style="opacity:0.5">No weapon types found</div>
                  <div class="card-sub">Check backend initialization</div>
               </div>
            </div>
          </div>
        `);
      } else if (state.view === 'categories') {
        const list = (state.categories.length ? state.categories : DEFAULT_CATEGORIES)
          .filter(c => !q || c.toLowerCase().includes(q));
        html = actionCardTemplate('back') + list.map(categoryTemplate).join('');
      } else if (state.view === 'skins') {
        const hasRaw = Array.isArray(state.skinsRaw);
        const sourceList = hasRaw ? state.skinsRaw : state.skins;

        const filtered = sourceList.filter((s) => {
          const nm = hasRaw ? String(s?.name ?? '') : getDisplayName(s);
          return !q || nm.toLowerCase().includes(q);
        });

        let list = filtered;

        if (list.length > 600) {
          list = list.slice(0, 150);
        } else if (list.length > 220) {
          list = list.slice(0, 220);
        }

        if (hasRaw) {
          const cat = state.currentCategory;
          list = list.map((s) => ({
            id: s.signature,
            name: s.name,
            signature: s.signature,
            category: cat,
            rarity: RARITY_OVERRIDES_BY_SIGNATURE[String(s.signature || '').trim().toUpperCase()] || ''
          }));
        }

        list = list.slice().sort((a, b) => {
          const ra = tierSortRank(a);
          const rb = tierSortRank(b);
          if (ra !== rb) return ra - rb;
          return getDisplayName(a).localeCompare(getDisplayName(b));
        });

        if (list.length > 150) list = list.slice(0, 150);

        renderCardsChunked(grid, actionCardTemplate('back'), list, cardTemplate, 22);
        return;
      }

      grid.innerHTML = html || `<div class="empty-state">No items found</div>`;
      requestAnimationFrame(() => grid.classList.remove('is-updating'));
      setupLazyImages();
    } else if (state.tab === 'configs') {
      renderConfigs();
    }
  } catch (err) {
    grid.innerHTML = `<div style="color:red; padding:20px;">Render Error: ${err.message}</div>`;
    requestAnimationFrame(() => grid.classList.remove('is-updating'));
  }
}


async function injectSkin(skinId) {
  const btn = document.querySelector(`[data-skin-id="${skinId}"]`);
  let skin = Array.from(state.skins).find(s => String(s.id) === String(skinId));
  if (!skin) {
    skin = Array.from(state.inventorySkins).find(s => String(s.id) === String(skinId));
  }

  if (btn) {
    btn.style.pointerEvents = 'none';
    btn.classList.add('is-injecting');
    const label = btn.querySelector('.card-skin');
    const oldText = label ? label.innerText : skinId;
    if (label) label.innerText = 'Injecting...';

    setTimeout(() => {
      btn.style.pointerEvents = 'auto';
      btn.classList.remove('is-injecting');
      if (label) label.innerText = oldText;
    }, 2000);
  }

  const sourceWeapon = state.replaceableWeapons.find(w => w.signature === state.sourceWeaponSig);
  const sourceName = sourceWeapon ? sourceWeapon.name : 'Unknown Weapon';
  const targetName = skin ? skin.name : skinId;

  showNotification(`${sourceName} ➜ ${targetName}`, 'info');



  sendNativeMessage(JSON.stringify({
    command: 'injectCategorizedSkin',
    category: state.currentCategory,
    skinId: skinId,
    sourceSig: state.sourceWeaponSig,
    address: state.selectedAddress 
  }));

  recordPresetStep({
    category: state.currentCategory,
    skinId: skinId,
    skinName: String(skin?.name ?? skinId),
    sourceSig: state.sourceWeaponSig,
    address: (typeof state.selectedAddress === 'number' && state.selectedAddress > 0) ? state.selectedAddress : 0
  });

  state.activeSkins.add(skinId);

  setTimeout(() => {
    requestSkins();
    renderCards();
  }, 500);
}





function showNotification(text, type = 'success') {
  const container = document.getElementById('notifications') || createNotificationContainer();
  const el = document.createElement('div');
  el.className = `notification ${type}`;
  el.innerHTML = `
    <div class="notification-body">${text}</div>
    <div class="notification-progress"></div>
  `;
  container.appendChild(el);

  const progress = el.querySelector('.notification-progress');
  const duration = 2000;

  if (progress) {
    progress.style.transition = `transform ${duration}ms linear`;
    progress.style.transform = 'scaleX(1)';
    setTimeout(() => {
      progress.style.transform = 'scaleX(0)';
    }, 10);
  }

  setTimeout(() => {
    el.style.animation = 'notify-out 0.4s cubic-bezier(0.2, 1, 0.3, 1) forwards';
    setTimeout(() => el.remove(), 400);
  }, duration);
}


function createNotificationContainer() {
  const c = document.createElement('div');
  c.id = 'notifications';
  c.style.cssText = 'position: fixed; bottom: 20px; right: 20px; z-index: 10000; display: flex; flex-direction: column; gap: 8px;';
  document.body.appendChild(c);
  return c;
}

function toggleSkin(skinId) {
  const skin = )__UTOPIA__");
        out.append(R"__UTOPIA__(state.inventorySkins.find((s) => s.id === skinId);
  const enabled = state.activeSkins.has(skinId) || (skin?.enabled ?? false);

  if (enabled) {
    sendNativeMessage(JSON.stringify({ command: 'removeSkin', id: skinId }));
    state.activeSkins.delete(skinId);

    const skinName = skin ? skin.name : skinId;
    showNotification(`${skinName} removed - reverted to original`, 'info');
  } else {
    sendNativeMessage(JSON.stringify({ command: 'applySkin', id: skinId }));
    state.activeSkins.add(skinId);

    const skinName = skin ? skin.name : skinId;
    showNotification(`${skinName} applied`, 'success');
  }
  renderCards();
  setTimeout(() => requestSkins(), 100);
}


function renderConfigs() {
  const host = document.getElementById('configsList');
  if (!host) return;

  const list = Array.isArray(state.presets) ? state.presets : [];
  if (!list.length) {
    host.innerHTML = '<div class="empty">No presets</div>';
    return;
  }

  const fmtDate = (s) => {
    const raw = String(s || '').trim();
    if (!raw) return '';
    const d = new Date(raw);
    if (!Number.isFinite(d.getTime())) return raw;
    const pad = (n) => String(n).padStart(2, '0');
    return `${d.getFullYear()}-${pad(d.getMonth() + 1)}-${pad(d.getDate())}`;
  };

  const pencilSvg = `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M12 20h8"/><path d="M16.5 3.5a2.1 2.1 0 0 1 3 3L8 18l-4 1 1-4 11.5-11.5z"/></svg>`;
  const dotsSvg = `<svg viewBox="0 0 24 24" fill="currentColor"><circle cx="7" cy="12" r="2.1"/><circle cx="12" cy="12" r="2.1"/><circle cx="17" cy="12" r="2.1"/></svg>`;

  host.innerHTML = list
    .map((p) => {
      const selected = String(state.selectedConfigId) === String(p.id);
      const created = fmtDate(p.createdDate);
      const stepsCount = Array.isArray(p.steps) ? p.steps.length : 0;
      const isLoaded = String(state.loadedPresetId || '') === String(p.id);
      return `
        <div class="config-row ${selected ? 'is-selected' : ''}" data-config-id="${p.id}">
          <div class="cfg-main">
            <div class="cfg-name">${p.name}
              <button class="cfg-ico-btn" type="button" data-rename="${p.id}" aria-label="Rename">${pencilSvg}</button>
            </div>
            <div class="cfg-meta">Modified: ${created}  |  Steps: ${stepsCount}</div>
          </div>
          <div class="cfg-actions">
            <button class="cfg-ico-btn" type="button" data-menu="${p.id}" aria-label="Menu">${dotsSvg}</button>
            <button class="cfg-btn ${isLoaded ? 'is-loaded' : ''}" type="button" data-apply="${p.id}" ${isLoaded ? 'disabled' : ''}>
              ${isLoaded ? 'Loaded' : 'Load'}
            </button>
          </div>
        </div>
      `;
    })
    .join('');

  host.querySelectorAll('[data-config-id]').forEach((row) => {
    row.addEventListener('click', (e) => {
      const target = e.target;
      if (target instanceof Element && target.closest('button')) return;
      state.selectedConfigId = row.getAttribute('data-config-id');
      renderConfigs();
    });
  });

  host.querySelectorAll('[data-apply]').forEach((b) => {
    b.addEventListener('click', (e) => {
      e.stopPropagation();
      if (b.hasAttribute('disabled')) return;
      const id = b.getAttribute('data-apply');
      const p = state.presets.find(x => String(x.id) === String(id));
      if (!p) return;
      applyPreset(p);
    });
  });

  host.querySelectorAll('[data-rename]').forEach((b) => {
    b.addEventListener('click', (e) => {
      e.stopPropagation();
      const id = b.getAttribute('data-rename');
      const p = state.presets.find(x => String(x.id) === String(id));
      if (!p) return;

      state.renamePresetId = String(p.id);
      const overlay = document.getElementById('renamePresetModal');
      const input = document.getElementById('renamePresetInput');
      if (overlay) overlay.style.display = 'flex';
      if (input) {
        input.value = String(p.name || '');
        setTimeout(() => input.focus(), 0);
        setTimeout(() => input.select(), 0);
      }
    });
  });

  host.querySelectorAll('[data-menu]').forEach((b) => {
    b.addEventListener('click', (e) => {
      e.stopPropagation();
      const id = b.getAttribute('data-menu');
      const p = state.presets.find(x => String(x.id) === String(id));
      if (!p) return;

      if (e.shiftKey) {
        exportPreset(p);
        return;
      }

      state.deletePresetId = String(p.id);
      const overlay = document.getElementById('deletePresetModal');
      const msg = document.getElementById('deletePresetMessage');
      if (msg) msg.textContent = `Delete config "${p.name}"?`;
      if (overlay) overlay.style.display = 'flex';
    });
  });
}

function normalizeCommand(cmd) {
  const s = String(cmd || '');
  if (s === 'getSkins') return 'getSkins';
  if (s === 'getActiveSkins') return 'getActiveSkins';
  if (s === 'getConfigs') return 'getConfigs';
  if (s === 'saveConfig') return 'saveConfig';
  if (s === 'loadConfig') return 'loadConfig';
  if (s === 'deleteConfig') return 'deleteConfig';
  if (s === 'applySkin') return 'applySkin';
  if (s === 'removeSkin') return 'removeSkin';
  if (s === 'getCategories') return 'getCategories';
  if (s === 'getSkinsByCategory') return 'getSkinsByCategory';
  if (s === 'getReplaceableWeapons') return 'getReplaceableWeapons';
  if (s === 'injectCategorizedSkin') return 'injectCategorizedSkin';
  return s;

}

function wire() {
  try {
    const splash = document.getElementById('splash');
    if (splash) {
      setTimeout(() => {
        splash.classList.add('is-hidden');
        setTimeout(() => {
          try { splash.remove(); } catch (e) { }
        }, 600);
      }, 3000);
    }
  } catch (e) { }

  try {
    setTimeout(() => {
      try {
        const cardsGrid = document.getElementById('cardsGrid');
        if (cardsGrid && cardsGrid.scrollHeight > cardsGrid.clientHeight) {
          enableSmoothWheelScroll(cardsGrid);
        }
        
        const configsList = document.getElementById('configsList');
        if (configsList && configsList.scrollHeight > configsList.clientHeight) {
          enableSmoothWheelScroll(configsList);
        }
        
        document.querySelectorAll('.modal-body').forEach((el) => {
          if (el && el.scrollHeight > el.clientHeight) {
            enableSmoothWheelScroll(el);
          }
        });
      } catch (e) {
      }
    }, 100);
  } catch (e) { }

  document.querySelectorAll('.nav-item').forEach((b) => {
    b.addEventListener('click', () => {
      const searchInput = document.getElementById('searchInput');
      if (searchInput && state.view === 'main') {
        searchInput.placeholder = `Search (${state.inventorySkins.length} skins in inventory)`;
      } else if (searchInput) {
        searchInput.placeholder = 'Search';
      }
      setTab(b.dataset.tab);
    });
  });

  const search = document.getElementById('searchInput');
  if (search) {
    search.addEventListener('input', () => {
      state.query = search.value;
      if (state.tab === 'inventory') renderCards();
    });
  }

  const btnCreatePreset = document.getElementById('btnCreatePreset');
  const createOverlay = document.getElementById('createPresetModal');
  const createInput = document.getElementById('createPresetInput');
  const closeCreate = document.getElementById('closeCreatePreset');
  const cancelCreate = document.getElementById('cancelCreatePreset');
  const confirmCreate = document.getElementById('confirmCreatePreset');

  const closeCreateModal = () => {
    if (createOverlay) createOverlay.style.display = 'none';
  };

  const doCreatePreset = () => {
    const steps = Array.isArray(state.presetSteps) ? state.presetSteps.slice() : [];
    if (!steps.length) {
      showNotification('No replacement steps yet. Do replacements first.', 'info');
      closeCreateModal();
      return;
    }

    const name = String(createInput?.value || '').trim();
    if (!name) return;

    const preset = {
      id: String(Date.now()),
      name,
      createdDate: new Date().toISOString(),
      steps
    };

    state.preset)__UTOPIA__");
        out.append(R"__UTOPIA__(s.unshift(preset);
    savePresets();
    showNotification(`Config created: ${name}`, 'success');
    closeCreateModal();
    if (state.tab === 'configs') renderConfigs();
  };

  if (btnCreatePreset) {
    btnCreatePreset.addEventListener('click', () => {
      const steps = Array.isArray(state.presetSteps) ? state.presetSteps.slice() : [];
      if (!steps.length) {
        showNotification('No replacement steps yet. Do replacements first.', 'info');
        return;
      }

      if (createOverlay) createOverlay.style.display = 'flex';
      if (createInput) {
        createInput.value = `Config ${state.presets.length + 1}`;
        setTimeout(() => createInput.focus(), 0);
        setTimeout(() => createInput.select(), 0);
      }
    });
  }

  const btnExportPreset = document.getElementById('btnExportPreset');
  if (btnExportPreset) {
    btnExportPreset.addEventListener('click', () => {
      const id = (
        state.selectedConfigId ??
        state.loadedPresetId ??
        (Array.isArray(state.presets) && state.presets.length ? state.presets[0].id : null)
      );
      if (!id) {
        showNotification('No config to export', 'info');
        return;
      }

      const p = (state.presets || []).find(x => String(x.id) === String(id));
      if (!p) {
        showNotification('Select a config to export', 'info');
        return;
      }

      exportPreset(p);
    });
  }

  if (closeCreate) closeCreate.addEventListener('click', closeCreateModal);
  if (cancelCreate) cancelCreate.addEventListener('click', closeCreateModal);
  if (createOverlay) {
    createOverlay.addEventListener('click', (e) => {
      if (e.target === createOverlay) closeCreateModal();
    });
  }
  if (confirmCreate) confirmCreate.addEventListener('click', doCreatePreset);
  if (createInput) {
    createInput.addEventListener('keydown', (e) => {
      if (e.key === 'Enter') doCreatePreset();
      if (e.key === 'Escape') closeCreateModal();
    });
  }

  const btnImportPreset = document.getElementById('btnImportPreset');
  const presetImport = document.getElementById('presetImport');
  if (btnImportPreset && presetImport) {
    btnImportPreset.addEventListener('click', () => presetImport.click());
    presetImport.addEventListener('change', async () => {
      try {
        const file = presetImport.files && presetImport.files[0];
        if (!file) return;
        const text = await file.text();
        const obj = JSON.parse(text);

        const rawList = normalizeImportedPresets(obj);
        const imported = rawList
          .map((x) => importPresetObject(x))
          .filter(Boolean);

        if (!imported.length) {
          showNotification('Invalid preset file', 'info');
          return;
        }

        imported.forEach((p) => {
          p.id = `${Date.now()}_${Math.random().toString(16).slice(2)}`;
          p.createdDate = new Date().toISOString();
        });

        state.presets = imported.concat(state.presets || []);
        savePresets();
        showNotification(`Imported: ${imported.length}`, 'success');
        if (state.tab === 'configs') renderConfigs();
      } catch (e) {
        showNotification('Import failed', 'info');
      } finally {
        presetImport.value = '';
      }
    });
  }

  const renameOverlay = document.getElementById('renamePresetModal');
  const renameInput = document.getElementById('renamePresetInput');
  const closeRename = document.getElementById('closeRenamePreset');
  const cancelRename = document.getElementById('cancelRenamePreset');
  const saveRename = document.getElementById('saveRenamePreset');

  const closeRenameModal = () => {
    state.renamePresetId = null;
    if (renameOverlay) renameOverlay.style.display = 'none';
  };

  if (closeRename) closeRename.addEventListener('click', closeRenameModal);
  if (cancelRename) cancelRename.addEventListener('click', closeRenameModal);
  if (renameOverlay) {
    renameOverlay.addEventListener('click', (e) => {
      if (e.target === renameOverlay) closeRenameModal();
    });
  }

  const doRename = () => {
    const id = state.renamePresetId;
    if (!id) return;
    const p = state.presets.find(x => String(x.id) === String(id));
    if (!p) return;
    const next = String(renameInput?.value || '').trim();
    if (!next) return;
    p.name = next;
    p.createdDate = new Date().toISOString();
    savePresets();
    closeRenameModal();
    if (state.tab === 'configs') renderConfigs();
  };

  if (saveRename) saveRename.addEventListener('click', doRename);
  if (renameInput) {
    renameInput.addEventListener('keydown', (e) => {
      if (e.key === 'Enter') doRename();
      if (e.key === 'Escape') closeRenameModal();
    });
  }

  const deleteOverlay = document.getElementById('deletePresetModal');
  const closeDelete = document.getElementById('closeDeletePreset');
  const cancelDelete = document.getElementById('cancelDeletePreset');
  const confirmDelete = document.getElementById('confirmDeletePreset');

  const closeDeleteModal = () => {
    state.deletePresetId = null;
    if (deleteOverlay) deleteOverlay.style.display = 'none';
  };

  if (closeDelete) closeDelete.addEventListener('click', closeDeleteModal);
  if (cancelDelete) cancelDelete.addEventListener('click', closeDeleteModal);
  if (deleteOverlay) {
    deleteOverlay.addEventListener('click', (e) => {
      if (e.target === deleteOverlay) closeDeleteModal();
    });
  }

  if (confirmDelete) {
    confirmDelete.addEventListener('click', () => {
      const id = state.deletePresetId;
      if (!id) return;
      state.presets = (state.presets || []).filter(x => String(x.id) !== String(id));
      if (String(state.loadedPresetId || '') === String(id)) state.loadedPresetId = null;
      if (String(state.selectedConfigId) === String(id)) state.selectedConfigId = null;
      savePresets();
      closeDeleteModal();
      if (state.tab === 'configs') renderConfigs();
    });
  }

  document.querySelectorAll('.icon-btn').forEach((b) => {
    b.addEventListener('click', () => {
      const action = b.dataset.action;
      if (action === 'minimize' || action === 'close') {
        sendNativeMessage(action);
      } else if (action === 'add-skin') {
        openAddSkins();
      } else {
        sendNativeMessage(action);
      }
    });
  });

  const dragAreas = ['.sidebar', '.topbar'];
  dragAreas.forEach(selector => {
    const el = document.querySelector(selector);
    if (el) {
      el.addEventListener('mousedown', (e) => {
        if (e.target === el || e.target.classList.contains('brand') || e.target.classList.contains('nav-group')) {
          sendNativeMessage('drag');
        }
      });
    }
  });

  const grid = document.getElementById('cardsGrid');
  if (grid) {
    grid.addEventListener('click', (e) => {
      const target = e.target.closest('[data-skin-id], [data-source-sig], [data-category], [data-action]');
      if (!target) return;

      if (target.hasAttribute('data-skin-id')) {
        const id = target.getAttribute('data-skin-id');
        if (state.view === 'skins') injectSkin(id);
        else toggleSkin(id);
      } else if (target.hasAttribute('data-source-sig')) {
        const sig = target.getAttribute('data-source-sig');
        const addr = target.getAttribute('data-address');
        selectSourceWeapon(sig, addr ? parseInt(addr) : 0);
      } else if (target.hasAttribute('data-category')) {
        selectCategory(target.getAttribute('data-category'));
      } else if (target.hasAttribute('data-action')) {
        const action = target.getAttribute('data-action');
        if (action === 'add') openAddSkins();
        else goBack();
      }
    });
  }

  window.scanCurrentSource = function () {
    if (!state.sourceWeaponSig) return;
    const btn = document.querySelector('button[onclick="scanCurr)__UTOPIA__");
        out.append(R"__UTOPIA__(entSource()"]');
    if (btn) btn.innerText = "Scanning...";
    sendNativeMessage(JSON.stringify({
      command: 'getInstances',
      signature: state.sourceWeaponSig
    }));
  };

  window.selectInstance = function (addr) {
    state.selectedAddress = addr ? addr : null;
    renderCards(); 
  };

  window.onNativeMessage = (message) => {
    try {
      if (typeof message === 'string') message = JSON.parse(message);
    } catch (e) {
    }

    const success = message?.success;
    const cmd = normalizeCommand(message?.command);
    const data = (
      message?.data ??
      message?.instances ??
      message?.result ??
      (Array.isArray(message) ? message : undefined)
    );

    if (success === false) {
      return;
    }


    if (cmd === 'getInstances') {
      state.instances = Array.isArray(data) ? data : [];
      if (!state.selectedAddress && Array.isArray(state.instances) && state.instances.length > 0) {
        const first = state.instances[0];
        const addr = (typeof first === 'number') ? first : Number(first?.address ?? first?.addr ?? first?.Address ?? 0);
        state.selectedAddress = addr > 0 ? addr : null;
      }
      if (typeof state._pendingInstancesResolve === 'function') {
        try { state._pendingInstancesResolve(state.instances); } catch (e) { }
        state._pendingInstancesResolve = null;
      }
      if (state.view === 'categories' || state.view === 'skins') renderCards();
    } else if (cmd === 'getSkins') {
      let list = data || [];
      if (typeof data === 'string') {
        try {
          list = JSON.parse(data);
        } catch (e) {
          list = [];
        }
      }

      if (Array.isArray(list)) {
        state.inventorySkins = list.map((x) => ({
          id: String(x.id ?? ''),
          name: String(x.name ?? ''),
          category: String(x.category ?? 'Category'),
          rarity: String(x.rarity ?? ''),
          imagePath: String(x.imagePath ?? ''),
          enabled: !!x.enabled
        }));
      }
      if (state.tab === 'inventory') renderCards();


    } else if (cmd === 'getCategories') {
      state.categories = Array.isArray(data) ? data : [];
      if (state.tab === 'inventory') renderCards();
    } else if (cmd === 'getReplaceableWeapons') {
      const list = Array.isArray(data) ? data : [];
      state.isScanning = false;
      state.replaceableWeapons = list;
      if (state.tab === 'inventory') renderCards();
    } else if (cmd === 'getSkinsByCategory') {
      const backendSkins = Array.isArray(data) ? data : [];
      if (backendSkins.length > 0) {
        state.skins = backendSkins
          .filter(x => {
            const k = String(x?.id || x?.signature || '').trim().toUpperCase();
            return k !== '3D 3F 01 00' && k !== 'D1 45 01 00';
          })
          .map(x => ({
            id: x.id || x.signature,
            name: x.name,
            signature: x.signature,
            category: x.category,
            rarity: x.rarity
          }));
      }
      if (state.tab === 'inventory') renderCards();
    } else if (cmd === 'getActiveSkins') {
      state.activeSkins = new Set(Array.isArray(data) ? data.map((x) => String(x.id ?? '')) : []);
      if (state.tab === 'inventory') renderCards();
    } else if (cmd === 'getConfigs') {
      state.configs = Array.isArray(data) ? data : [];
      if (state.tab === 'configs') renderConfigs();
    }
  };

  setTab('inventory');
}

window.addEventListener('load', wire);

try { loadPresets(); } catch (e) { }
)__UTOPIA__");
        return out;
    }();
    return k;
}
