// PUBG Inventory & Looting Manager - Frontend Controller
let g_state = null;
let g_apiBase = "";
let g_wasmModule = null;
let g_runtimeMode = "api";
let g_groundReverse = false;
let g_clearedLogCount = 0;
let g_activeTab = "tab-all";
let g_isActionPending = false;
let g_pollTimer = null;

function updateRuntimeBadge() {
  const tag = document.getElementById("runtime-mode-tag");
  if (!tag) return;
  if (g_runtimeMode === "wasm") {
    tag.textContent = "C++ WASM";
    tag.classList.add("is-wasm");
  } else {
    tag.textContent = "Server C++";
    tag.classList.remove("is-wasm");
  }
}

async function initRuntime() {
  const isLocalHost =
    window.location.hostname === "localhost" ||
    window.location.hostname === "127.0.0.1";
  const currentPort = window.location.port;

  // Jika dibuka langsung dari server C++ lokal (./pubg_gui di port 8080/8085), gunakan HTTP API
  if (isLocalHost && (currentPort === "8080" || currentPort === "8085")) {
    g_runtimeMode = "api";
    g_apiBase = "";
    updateRuntimeBadge();
    return;
  }

  // Selain itu (mis. deploy static Vercel), jalankan C++ core langsung via WebAssembly
  if (typeof createPubgWasm === "function") {
    try {
      if (!g_wasmModule) {
        g_wasmModule = await createPubgWasm();
        g_wasmModule._wasm_init();
      }
      g_runtimeMode = "wasm";
      updateRuntimeBadge();
      return;
    } catch (err) {
      console.error("Gagal menginisialisasi WebAssembly C++:", err);
    }
  }

  g_runtimeMode = "api";
  await resolveApiBase();
  updateRuntimeBadge();
}

async function resolveApiBase() {
  const currentPort = window.location.port;
  if (currentPort === "8080" || currentPort === "8085") {
    g_apiBase = "";
    return;
  }

  const candidatePorts = ["8080", "8085"];
  for (const p of candidatePorts) {
    try {
      const res = await fetch(`http://localhost:${p}/api/state`, { method: "GET" });
      if (res.ok) {
        g_apiBase = `http://localhost:${p}`;
        return;
      }
    } catch (e) {
      // Lanjut cek kandidat port berikutnya
    }
  }
  g_apiBase = "http://localhost:8080";
}

document.addEventListener("DOMContentLoaded", async () => {
  setupEventListeners();
  setupTabs();
  await initRuntime();
  await loadState();
  if (g_runtimeMode === "api") {
    g_pollTimer = setInterval(() => {
      if (!g_isActionPending) {
        loadState();
      }
    }, 3000);
  }
});

function setupEventListeners() {
  document.getElementById("btn-airdrop").addEventListener("click", () => {
    executeAction({ action: "spawn_loot" });
  });

  document.getElementById("btn-reset").addEventListener("click", async () => {
    g_clearedLogCount = 0;
    g_groundReverse = false;
    const orderBtn = document.getElementById("btn-ground-order");
    if (orderBtn) {
      orderBtn.setAttribute("aria-pressed", "false");
      orderBtn.textContent = "Urutan: Head ke Tail";
    }
    await executeAction({ action: "reset" });
    ["ground-items-list", "bag-items-list", "weapons-list"].forEach((id) => {
      const el = document.getElementById(id);
      if (el) el.scrollTop = 0;
    });
  });

  document.getElementById("backpack-select").addEventListener("change", (e) => {
    executeAction({ action: "set_backpack", level: parseInt(e.target.value, 10) });
  });

  document.getElementById("btn-ground-order").addEventListener("click", (e) => {
    g_groundReverse = !g_groundReverse;
    const btn = e.currentTarget;
    btn.setAttribute("aria-pressed", String(g_groundReverse));
    btn.textContent = g_groundReverse ? "Urutan: Tail ke Head" : "Urutan: Head ke Tail";
    if (g_state) {
      renderGroundItems(g_state.groundItems, g_state.equippedWeapons);
      renderMemoryTracer(g_state);
    }
  });

  document.getElementById("btn-clear-log").addEventListener("click", () => {
    if (g_state && Array.isArray(g_state.logs)) {
      g_clearedLogCount = g_state.logs.length;
      renderLogs(g_state.logs);
    }
  });

  document.getElementById("btn-retry-conn").addEventListener("click", async () => {
    await initRuntime();
    await loadState();
  });

  document.getElementById("btn-close-feedback").addEventListener("click", hideFeedback);

  document.addEventListener("keydown", (e) => {
    if (e.key === "Escape") {
      const fb = document.getElementById("action-feedback");
      if (fb && !fb.hidden) {
        hideFeedback();
      }
    }
  });
}

function setupTabs() {
  const tabs = Array.from(document.querySelectorAll('[role="tab"]'));
  tabs.forEach((tab, index) => {
    tab.addEventListener("click", () => activateTab(tab.id));
    tab.addEventListener("keydown", (e) => {
      let nextIdx = -1;
      if (e.key === "ArrowRight") nextIdx = (index + 1) % tabs.length;
      else if (e.key === "ArrowLeft") nextIdx = (index - 1 + tabs.length) % tabs.length;
      else if (e.key === "Home") nextIdx = 0;
      else if (e.key === "End") nextIdx = tabs.length - 1;

      if (nextIdx !== -1) {
        e.preventDefault();
        tabs[nextIdx].focus();
        activateTab(tabs[nextIdx].id);
      }
    });
  });
}

function activateTab(tabId) {
  g_activeTab = tabId;
  const tabs = document.querySelectorAll('[role="tab"]');
  tabs.forEach((tab) => {
    const selected = tab.id === tabId;
    tab.setAttribute("aria-selected", String(selected));
    tab.setAttribute("tabindex", selected ? "0" : "-1");
  });

  const panelDll = document.getElementById("panel-dll");
  const panelMll = document.getElementById("panel-mll");

  if (tabId === "tab-all") {
    panelDll.hidden = false;
    panelMll.hidden = false;
  } else if (tabId === "tab-dll") {
    panelDll.hidden = false;
    panelMll.hidden = true;
  } else if (tabId === "tab-mll") {
    panelDll.hidden = true;
    panelMll.hidden = false;
  }
}

function showFeedback(success, message) {
  const box = document.getElementById("action-feedback");
  const badge = document.getElementById("feedback-badge");
  const text = document.getElementById("feedback-text");
  if (!box || !badge || !text) return;

  box.classList.remove("alert-success", "alert-error");
  if (success) {
    box.classList.add("alert-success");
    badge.textContent = "BERHASIL";
  } else {
    box.classList.add("alert-error");
    badge.textContent = "DITOLAK";
  }
  text.textContent = message;
  box.hidden = false;
}

function hideFeedback() {
  const box = document.getElementById("action-feedback");
  if (box) box.hidden = true;
}

function setConnectionError(isError) {
  const banner = document.getElementById("connection-banner");
  if (!banner) return;
  banner.hidden = !isError;
}

async function loadState() {
  if (g_runtimeMode === "wasm" && g_wasmModule) {
    try {
      const stateJson = g_wasmModule.ccall("wasm_get_state", "string", [], []);
      g_state = JSON.parse(stateJson);
      setConnectionError(false);
      renderAll(g_state);
    } catch (err) {
      setConnectionError(true);
      if (!g_state) {
        renderConnectionErrorStates();
      }
    }
    return;
  }

  try {
    const res = await fetch(`${g_apiBase}/api/state`);
    if (!res.ok) throw new Error(`HTTP ${res.status}`);
    g_state = await res.json();
    setConnectionError(false);
    renderAll(g_state);
  } catch (err) {
    setConnectionError(true);
    if (!g_state) {
      renderConnectionErrorStates();
    }
  }
}

function renderConnectionErrorStates() {
  const errHtml = `
    <div class="state-box">
      <strong>Koneksi ke server C++ gagal</strong>
      Jalankan <code>./pubg_gui</code> atau <code>make run</code> di Terminal, lalu tekan Hubungkan Ulang.
    </div>
  `;
  document.getElementById("ground-items-list").innerHTML = errHtml;
  document.getElementById("bag-items-list").innerHTML = errHtml;
  document.getElementById("weapons-list").innerHTML = errHtml;
  document.getElementById("dll-tracer-display").innerHTML = errHtml;
  document.getElementById("mll-tracer-display").innerHTML = errHtml;
  document.getElementById("audit-log-list").innerHTML = `<li class="state-box">Menunggu koneksi backend C++...</li>`;
}

async function executeAction(params) {
  g_isActionPending = true;
  try {
    if (g_runtimeMode === "wasm" && g_wasmModule) {
      const respStr = g_wasmModule.ccall(
        "wasm_handle_action",
        "string",
        ["string", "number", "number", "string", "number"],
        [
          String(params.action || ""),
          Number(params.idItem || 0),
          Number(params.idWeapon || 0),
          String(params.slotType || ""),
          Number(params.level || 0)
        ]
      );
      const result = JSON.parse(respStr);
      setConnectionError(false);
      if (result && result.message) {
        showFeedback(Boolean(result.success), result.message);
      }
      await loadState();
      return;
    }

    const urlParams = new URLSearchParams(params).toString();
    let res = await fetch(`${g_apiBase}/api/action`, {
      method: "POST",
      headers: { "Content-Type": "application/x-www-form-urlencoded" },
      body: urlParams
    });

    if (!res.ok) {
      res = await fetch(`${g_apiBase}/api/action?${urlParams}`);
    }
    if (!res.ok) throw new Error(`HTTP ${res.status}`);

    const result = await res.json();
    setConnectionError(false);
    if (result && result.message) {
      showFeedback(Boolean(result.success), result.message);
    }
    await loadState();
  } catch (err) {
    setConnectionError(true);
    showFeedback(false, "Gagal mengirim perintah ke runtime C++. Periksa koneksi atau muat ulang halaman.");
  } finally {
    g_isActionPending = false;
  }
}

function renderAll(state) {
  renderPlayerHUD(state.player);
  renderGroundItems(state.groundItems, state.equippedWeapons);
  renderBagItems(state.bagItems, state.equippedWeapons);
  renderEquippedWeapons(state.equippedWeapons);
  renderMemoryTracer(state);
  renderLogs(state.logs);
}

function renderPlayerHUD(player) {
  document.getElementById("player-name").textContent = player.name;
  const summaryEl = document.getElementById("profile-summary");
  if (summaryEl) {
    summaryEl.textContent = `Senjata: ${player.weaponCount}/2 | Tas: ${player.bagCount} item | Lantai: ${player.groundCount} item`;
  }

  const wtPercent = player.maxWeight > 0
    ? Math.min(100, (player.currentWeight / player.maxWeight) * 100)
    : 0;
  const wtBar = document.getElementById("weight-bar");
  const track = document.getElementById("weight-progress");
  wtBar.style.width = `${wtPercent}%`;

  if (track) {
    track.setAttribute("aria-valuemax", String(player.maxWeight));
    track.setAttribute("aria-valuenow", String(player.currentWeight));
  }

  document.getElementById("weight-value").textContent = `${player.currentWeight} / ${player.maxWeight} WT`;

  const sisa = player.maxWeight - player.currentWeight;
  document.getElementById("weight-sisa").textContent = `Sisa ruang: ${sisa} WT (validasi kapasitas O(1) aktif)`;

  const statusLabel = document.getElementById("weight-status-label");
  wtBar.classList.remove("is-warning", "is-danger");
  if (wtPercent >= 90) {
    wtBar.classList.add("is-danger");
    if (statusLabel) statusLabel.textContent = "Hampir Penuh";
  } else if (wtPercent >= 70) {
    wtBar.classList.add("is-warning");
    if (statusLabel) statusLabel.textContent = "Sedang";
  } else {
    if (statusLabel) statusLabel.textContent = "Longgar";
  }

  const select = document.getElementById("backpack-select");
  if (String(select.value) !== String(player.backpackLevel)) {
    select.value = String(player.backpackLevel);
  }

  const backpackEl = document.getElementById("backpack-visual");
  if (backpackEl && window.PubgSvg) {
    backpackEl.innerHTML = window.PubgSvg.getBackpackSvg(player.backpackLevel);
  }
}

function getCategoryThumbClass(kategori) {
  if (kategori === "Weapon") return "thumb-weapon";
  if (kategori === "Attachment") return "thumb-mod";
  if (kategori === "Medical") return "thumb-med";
  if (kategori === "Ammo") return "thumb-ammo";
  return "";
}

function renderGroundItems(items, equippedWeapons) {
  const container = document.getElementById("ground-items-list");
  if (!items || items.length === 0) {
    container.innerHTML = `
      <div class="state-box">
        <strong>Area ground loot kosong</strong>
        Gunakan tombol Panggil Air Drop di atas atau buang item dari tas untuk memunculkan barang di lantai.
      </div>
    `;
    return;
  }

  const ordered = g_groundReverse ? [...items].reverse() : items;

  container.innerHTML = ordered.map((item) => {
    const isWep = item.kategori === "Weapon";
    const canDirectEquip = isWep && equippedWeapons.length < 2;
    const catClass = isWep ? "cat-weapon" : "";
    const thumbSvg = window.PubgSvg ? window.PubgSvg.getItemIconSvg(item) : "";
    const thumbClass = getCategoryThumbClass(item.kategori);

    return `
      <div class="item-card">
        <div class="item-row">
          <div class="item-thumb ${thumbClass}" aria-hidden="true">${thumbSvg}</div>
          <div class="item-body">
            <div class="item-top">
              <div class="item-name-group">
                <span class="item-name">${escapeHtml(item.namaItem)}</span>
                <span class="cat-badge ${catClass}">${escapeHtml(item.kategori)}</span>
              </div>
              <span class="hex-addr" title="Alamat heap node Doubly Linked List">${escapeHtml(item.nodeAddress)}</span>
            </div>
            <div class="item-meta">
              <span>Bobot: <strong>${item.weight} WT</strong> | ${getItemMetaText(item)}</span>
              <span>ID: ${item.idItem}</span>
            </div>
          </div>
        </div>
        <div class="item-actions">
          <button type="button" class="btn btn-small ${canDirectEquip ? "btn-primary" : ""}" onclick="executeAction({action: 'loot', idItem: ${item.idItem}})">
            ${canDirectEquip ? "Loot dan Equip ke Slot" : "Ambil ke Tas"}
          </button>
        </div>
      </div>
    `;
  }).join("");
}

function renderBagItems(items, equippedWeapons) {
  const container = document.getElementById("bag-items-list");
  if (!items || items.length === 0) {
    container.innerHTML = `
      <div class="state-box">
        <strong>Tas ransel masih kosong</strong>
        Ambil item dari kolom Ground Loot di sebelah kiri untuk mulai mengisi kapasitas tas.
      </div>
    `;
    return;
  }

  container.innerHTML = items.map((item) => {
    const isWep = item.kategori === "Weapon";
    const catClass = isWep ? "cat-weapon" : "";
    const thumbSvg = window.PubgSvg ? window.PubgSvg.getItemIconSvg(item) : "";
    const thumbClass = getCategoryThumbClass(item.kategori);
    let actionsHtml = "";

    if (item.kategori === "Attachment") {
      if (equippedWeapons.length === 0) {
        actionsHtml += `<button type="button" class="btn btn-small" disabled title="Pasang senjata primer terlebih dahulu">Pasang Mod (Butuh Senjata)</button>`;
      } else {
        equippedWeapons.forEach((wep) => {
          actionsHtml += `
            <button type="button" class="btn btn-small" onclick="executeAction({action: 'equip_mod', idWeapon: ${wep.idItem}, idItem: ${item.idItem}})">
              Pasang ke ${escapeHtml(wep.namaItem)}
            </button>
          `;
        });
      }
    } else if (isWep) {
      if (equippedWeapons.length < 2) {
        actionsHtml += `
          <button type="button" class="btn btn-small btn-primary" onclick="executeAction({action: 'equip_weapon', idWeapon: ${item.idItem}})">
            Equip ke Slot Senjata
          </button>
        `;
      } else {
        actionsHtml += `<button type="button" class="btn btn-small" disabled title="Kedua slot senjata sudah terisi">Slot Senjata Penuh</button>`;
      }
    }

    actionsHtml += `
      <button type="button" class="btn btn-small btn-danger" onclick="executeAction({action: 'drop', idItem: ${item.idItem}})">
        Buang ke Lantai
      </button>
    `;

    return `
      <div class="item-card">
        <div class="item-row">
          <div class="item-thumb ${thumbClass}" aria-hidden="true">${thumbSvg}</div>
          <div class="item-body">
            <div class="item-top">
              <div class="item-name-group">
                <span class="item-name">${escapeHtml(item.namaItem)}</span>
                <span class="cat-badge ${catClass}">${escapeHtml(item.kategori)}</span>
              </div>
              <span class="hex-addr" title="Alamat heap node Doubly Linked List">${escapeHtml(item.nodeAddress)}</span>
            </div>
            <div class="item-meta">
              <span>Bobot: <strong>${item.weight} WT</strong> | ${getItemMetaText(item)}</span>
              <span>ID: ${item.idItem}</span>
            </div>
          </div>
        </div>
        <div class="item-actions">
          ${actionsHtml}
        </div>
      </div>
    `;
  }).join("");
}

function renderEquippedWeapons(weapons) {
  const container = document.getElementById("weapons-list");
  const standardSlots = ["Scope", "Muzzle", "Magazine", "Grip"];
  let html = "";

  for (let slot = 1; slot <= 2; slot++) {
    const wep = weapons && weapons[slot - 1];

    if (!wep) {
      const emptyBay = window.PubgSvg ? window.PubgSvg.getEmptyWeaponSlotSvg(slot) : "";
      html += `
        <div class="weapon-slot-card">
          <div class="weapon-header">
            <div class="weapon-title-group">
              <span class="slot-marker is-empty">SLOT ${slot}</span>
              <span class="weapon-name">Kosong</span>
            </div>
          </div>
          <div class="weapon-bay is-empty">${emptyBay}</div>
          <div class="state-box">
            Belum ada senjata terpasang. Ambil senjata dari Ground Loot atau Tas untuk mengisi slot ini.
          </div>
        </div>
      `;
    } else {
      const mods = wep.childMods || [];
      const modCount = mods.length;
      const modsBySlot = {};
      mods.forEach((m) => {
        if (m && m.slotType) modsBySlot[m.slotType] = m;
      });

      const slotOrder = [...standardSlots];
      mods.forEach((m) => {
        if (m && m.slotType && !slotOrder.includes(m.slotType)) {
          slotOrder.push(m.slotType);
        }
      });

      const weaponBaySvg = window.PubgSvg
        ? window.PubgSvg.getWeaponBaySvg(wep.namaItem, wep.subType, mods)
        : "";

      const modMatrixHtml = slotOrder.map((slotName) => {
        const mod = modsBySlot[slotName];
        const miniIcon = window.PubgSvg ? window.PubgSvg.getSlotMiniIconSvg(slotName, Boolean(mod)) : "";

        if (mod) {
          return `
            <div class="mod-slot-tile is-attached">
              <div class="mod-slot-top">
                <span class="mod-slot-head">
                  ${miniIcon}
                  <span class="mod-slot-label">${escapeHtml(slotName)}</span>
                </span>
                <span class="hex-addr" title="Alamat Child NodeAttachment">${escapeHtml(mod.nodeAddress)}</span>
              </div>
              <div class="mod-slot-name">${escapeHtml(mod.namaItem)}</div>
              <div class="mod-slot-foot">
                <span class="mod-slot-wt">${mod.weight} WT</span>
                <button type="button" class="btn btn-tiny btn-danger" onclick="executeAction({action: 'unequip_mod', idWeapon: ${wep.idItem}, slotType: '${escapeHtml(mod.slotType)}'})">
                  Lepas Mod
                </button>
              </div>
            </div>
          `;
        }

        return `
          <div class="mod-slot-tile is-empty">
            <div class="mod-slot-top">
              <span class="mod-slot-head">
                ${miniIcon}
                <span class="mod-slot-label is-muted">${escapeHtml(slotName)}</span>
              </span>
              <span class="mod-null-tag">NULL</span>
            </div>
            <div class="mod-slot-empty-text">Slot kosong</div>
          </div>
        `;
      }).join("");

      html += `
        <div class="weapon-slot-card is-occupied">
          <div class="weapon-header">
            <div class="weapon-title-group">
              <span class="slot-marker">SLOT ${slot}</span>
              <span class="weapon-name">${escapeHtml(wep.namaItem)}</span>
              <span class="cat-badge">${escapeHtml(wep.subType)}</span>
            </div>
            <span class="hex-addr" title="Alamat Parent NodeWeapon">Parent: ${escapeHtml(wep.nodeAddress)}</span>
          </div>

          <div class="weapon-bay is-live">${weaponBaySvg}</div>

          <div class="weapon-info-bar">
            <span>ID: <strong>${wep.idItem}</strong></span>
            <span>Bobot: <strong>${wep.weight} WT</strong></span>
            <span>Child Mod: <strong>${modCount}/4 terpasang</strong></span>
          </div>

          <div class="child-mods-box">
            <div class="child-mods-title">4 Slot Attachment Indikator (Multi Linked List)</div>
            <div class="mod-slot-grid">
              ${modMatrixHtml}
            </div>
          </div>

          <button type="button" class="btn btn-small btn-danger" onclick="executeAction({action: 'unequip_weapon', idWeapon: ${wep.idItem}})">
            Lepas Senjata (Cascade Unequip Mods)
          </button>
        </div>
      `;
    }
  }

  container.innerHTML = html;
}

function renderDllChain(title, items, reverse) {
  const ordered = reverse ? [...items].reverse() : items;
  if (!ordered || ordered.length === 0) {
    return `
      <div>
        <div class="dll-group-label">${escapeHtml(title)}</div>
        <div class="state-box">List kosong (first = NULL, last = NULL). Tambahkan item agar node heap dialokasikan.</div>
      </div>
    `;
  }

  const arrow = reverse ? "&larr; prev / next &rarr;" : "&harr;";
  const nodesHtml = ordered.map((node, idx) => {
    const connector = idx + 1 < ordered.length ? `<span class="dll-arrow" aria-hidden="true">${arrow}</span>` : "";
    const isHead = (!reverse && idx === 0) || (reverse && idx === ordered.length - 1);
    const isTail = (!reverse && idx === ordered.length - 1) || (reverse && idx === 0);
    let markerHtml = "";
    if (isHead && isTail) {
      markerHtml = `<span class="node-role-tag">HEAD / TAIL</span>`;
    } else if (isHead) {
      markerHtml = `<span class="node-role-tag">HEAD</span>`;
    } else if (isTail) {
      markerHtml = `<span class="node-role-tag is-tail">TAIL</span>`;
    }

    return `
      <div class="dll-node-box ${isHead ? "is-head" : ""}">
        <div class="dll-node-head-row">
          <div class="dll-node-title">${escapeHtml(node.namaItem)}</div>
          ${markerHtml}
        </div>
        <div class="dll-node-ptrs">
          <span>addr: <strong class="hex-addr">${escapeHtml(node.nodeAddress)}</strong></span>
          <span>prev: ${escapeHtml(node.prevAddress)}</span>
          <span>next: ${escapeHtml(node.nextAddress)}</span>
        </div>
      </div>
      ${connector}
    `;
  }).join("");

  return `
    <div>
      <div class="dll-group-label">${escapeHtml(title)} (${ordered.length} node aktif${reverse ? ", urutan mundur dari Tail ke Head" : ""})</div>
      <div class="dll-chain-scroll" role="region" aria-label="${escapeHtml(title)}" tabindex="0">
        <span class="dll-null-pill">NULL</span>
        <span class="dll-arrow" aria-hidden="true">&larr;</span>
        ${nodesHtml}
        <span class="dll-arrow" aria-hidden="true">&rarr;</span>
        <span class="dll-null-pill">NULL</span>
      </div>
    </div>
  `;
}

function renderMemoryTracer(state) {
  const dllContainer = document.getElementById("dll-tracer-display");
  dllContainer.innerHTML =
    renderDllChain("1. Ground Loot (Lantai)", state.groundItems || [], g_groundReverse) +
    renderDllChain("2. Isi Tas Ransel (Backpack)", state.bagItems || [], false);

  const mllContainer = document.getElementById("mll-tracer-display");
  const weapons = state.equippedWeapons || [];

  if (weapons.length === 0) {
    mllContainer.innerHTML = `
      <div class="state-box">
        <strong>ListWeapon.first = NULL</strong>
        Belum ada senjata induk terpasang. Ambil senjata dari Ground Loot untuk membentuk hierarki Multi Linked List.
      </div>
    `;
    return;
  }

  mllContainer.innerHTML = weapons.map((wep, idx) => {
    const mods = wep.childMods || [];
    const firstChild = mods.length > 0 ? mods[0].nodeAddress : "NULL";
    const miniWepSvg = window.PubgSvg
      ? window.PubgSvg.getItemIconSvg({ kategori: "Weapon", namaItem: wep.namaItem, subType: wep.subType })
      : "";
    const childrenHtml = mods.length > 0
      ? `<ul class="mll-children-list">
          ${mods.map((mod, mIdx) => `
            <li class="mll-child-item">
              <span class="mll-child-label">
                ${window.PubgSvg ? window.PubgSvg.getSlotMiniIconSvg(mod.slotType, true) : ""}
                <span><strong>Child ${mIdx + 1} [${escapeHtml(mod.slotType)}]:</strong> ${escapeHtml(mod.namaItem)}</span>
              </span>
              <span class="mll-ptrs-line">addr: <span class="hex-addr">${escapeHtml(mod.nodeAddress)}</span> | next: ${escapeHtml(mod.nextAddress)}</span>
            </li>
          `).join("")}
        </ul>`
      : `<div class="state-box">childMods = NULL (belum ada attachment pada senjata ini)</div>`;

    const nextConnector = idx + 1 < weapons.length
      ? `<div class="mll-next-connector">next weapon pointer &rarr; ${escapeHtml(wep.nextAddress)}</div>`
      : `<div class="mll-next-connector">next weapon pointer &rarr; NULL</div>`;

    return `
      <div class="mll-parent-card">
        <div class="mll-parent-head">
          <div class="mll-parent-title-wrap">
            <div class="mll-mini-thumb" aria-hidden="true">${miniWepSvg}</div>
            <span class="mll-parent-name">Parent ${idx + 1}: ${escapeHtml(wep.namaItem)} [${escapeHtml(wep.subType)}]</span>
          </div>
          <span class="hex-addr">${escapeHtml(wep.nodeAddress)}</span>
        </div>
        <div class="mll-ptrs-line">
          childMods &rarr; ${escapeHtml(firstChild)} | next &rarr; ${escapeHtml(wep.nextAddress)} | Bobot: ${wep.weight} WT
        </div>
        ${childrenHtml}
      </div>
      ${nextConnector}
    `;
  }).join("");
}

function renderLogs(logs) {
  const container = document.getElementById("audit-log-list");
  if (!logs || logs.length <= g_clearedLogCount) {
    container.innerHTML = `
      <li class="state-box">
        <strong>Belum ada riwayat operasi baru</strong>
        Lakukan aksi Loot, Pasang Mod, Drop, atau Panggil Air Drop untuk melihat catatan operasi heap C++.
      </li>
    `;
    return;
  }

  const visibleLogs = logs.slice(g_clearedLogCount).slice(-20).reverse();
  container.innerHTML = visibleLogs.map((line) => {
    let cls = "";
    if (line.includes("_OK]") || line.includes("[INIT]") || line.includes("[STATE]")) cls = "is-ok";
    else if (line.includes("_FAIL]") || line.includes("[ERROR]")) cls = "is-fail";
    else if (line.includes("[CASCADE]")) cls = "is-cascade";
    else if (line.includes("[SPAWN]")) cls = "is-spawn";

    return `<li class="audit-item ${cls}"><span class="audit-msg">${escapeHtml(line)}</span></li>`;
  }).join("");
}

function getItemMetaText(item) {
  if (item.kategori === "Weapon") return `Tipe: ${escapeHtml(item.subType)}`;
  if (item.kategori === "Attachment") return `Slot Mod: ${escapeHtml(item.subType)}`;
  if (item.kategori === "Medical") return "Item Medis (Inventori)";
  if (item.kategori === "Ammo") return "Amunisi";
  return "-";
}

function escapeHtml(str) {
  if (!str) return "";
  return String(str)
    .replace(/&/g, "&amp;")
    .replace(/</g, "&lt;")
    .replace(/>/g, "&gt;")
    .replace(/"/g, "&quot;");
}
