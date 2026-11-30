// PUBG Inventory Manager - Frontend Controller
let g_state = null;
let g_apiBase = ""; // Akan diatur secara dinamis

// Temukan endpoint backend C++ secara cerdas
async function resolveApiBase() {
  const currentPort = window.location.port;
  // Jika dibuka langsung dari port server C++ (8080 atau 8085)
  if (currentPort === "8080" || currentPort === "8085") {
    g_apiBase = "";
    return;
  }

  // Jika dibuka melalui VS Code 'Go Live' (Live Server port 5500, dsb.)
  const candidatePorts = ["8080", "8085"];
  for (const p of candidatePorts) {
    try {
      const res = await fetch(`http://localhost:${p}/api/state`, { method: "GET" });
      if (res.ok) {
        g_apiBase = `http://localhost:${p}`;
        console.log(`[CONNECT] Terhubung ke Backend C++ di port ${p}`);
        return;
      }
    } catch (e) {
      // Coba port berikutnya
    }
  }

  // Fallback default
  g_apiBase = "http://localhost:8080";
}

// Initialize
document.addEventListener("DOMContentLoaded", async () => {
  setupEventListeners();
  await resolveApiBase();
  await loadState();
  // Poll state periodically for real-time reactivity
  setInterval(loadState, 2500);
});

function setupEventListeners() {
  document.getElementById("btn-airdrop").addEventListener("click", () => {
    executeAction({ action: "spawn_loot" });
  });

  document.getElementById("btn-reset").addEventListener("click", () => {
    executeAction({ action: "reset" });
  });

  document.getElementById("backpack-select").addEventListener("change", (e) => {
    executeAction({ action: "set_backpack", level: parseInt(e.target.value) });
  });

  document.getElementById("btn-clear-log").addEventListener("click", () => {
    document.getElementById("terminal-log").innerHTML = "";
  });
}

async function loadState() {
  try {
    const res = await fetch(`${g_apiBase}/api/state`);
    if (!res.ok) throw new Error("Gagal mengambil state dari server C++");
    g_state = await res.json();
    
    // Sembunyikan banner peringatan jika terhubung
    const banner = document.getElementById("connection-banner");
    if (banner) banner.style.display = "none";

    renderAll(g_state);
  } catch (err) {
    console.warn("Gagal terhubung ke server C++:", err);
    // Tampilkan banner panduan jika tidak bisa konek
    const banner = document.getElementById("connection-banner");
    if (banner) banner.style.display = "flex";
  }
}

async function executeAction(params) {
  try {
    const urlParams = new URLSearchParams(params).toString();
    const res = await fetch(`${g_apiBase}/api/action`, {
      method: "POST",
      headers: { "Content-Type": "application/x-www-form-urlencoded" },
      body: urlParams
    });
    if (!res.ok) throw new Error("Aksi gagal dieksekusi");
    const result = await res.json();
    // Sembunyikan banner jika aksi sukses
    const banner = document.getElementById("connection-banner");
    if (banner) banner.style.display = "none";
    // Refresh state immediately after action
    await loadState();
  } catch (err) {
    console.error("Gagal menjalankan aksi via POST, mencoba fallback GET:", err);
    try {
      const urlParams = new URLSearchParams(params).toString();
      const resFallback = await fetch(`${g_apiBase}/api/action?${urlParams}`);
      if (resFallback.ok) {
        const banner = document.getElementById("connection-banner");
        if (banner) banner.style.display = "none";
        await loadState();
        return;
      }
    } catch (e) {
      console.error("Fallback gagal:", e);
    }
    const banner = document.getElementById("connection-banner");
    if (banner) banner.style.display = "flex";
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
    summaryEl.textContent = `Senjata: ${player.weaponCount}/2 • Tas: ${player.bagCount} Item • Lantai: ${player.groundCount} Item`;
  }

  // Weight Bar
  const wtPercent = Math.min(100, (player.currentWeight / player.maxWeight) * 100);
  const wtBar = document.getElementById("weight-bar");
  wtBar.style.width = `${wtPercent}%`;
  document.getElementById("weight-value").textContent = `${player.currentWeight} / ${player.maxWeight} WT`;
  
  const sisa = player.maxWeight - player.currentWeight;
  document.getElementById("weight-sisa").textContent = `Sisa Ruang: ${sisa} WT • Validasi bobot aktif (O(1) Check)`;

  wtBar.classList.remove("warning", "danger");
  if (wtPercent >= 90) {
    wtBar.classList.add("danger");
  } else if (wtPercent >= 70) {
    wtBar.classList.add("warning");
  }

  // Backpack select sync
  const select = document.getElementById("backpack-select");
  if (select.value != player.backpackLevel) {
    select.value = player.backpackLevel;
  }
}

function renderGroundItems(items, equippedWeapons) {
  const container = document.getElementById("ground-items-list");
  if (!items || items.length === 0) {
    container.innerHTML = `<div class="empty-slot">Tidak ada item di sekitar tanah (Ground kosong).</div>`;
    return;
  }

  container.innerHTML = items.map(item => {
    const tagClass = getTagClass(item.kategori);
    const isWep = item.kategori === "Weapon";
    const canDirectEquip = isWep && (equippedWeapons.length < 2);

    return `
      <div class="item-card">
        <div class="item-top">
          <div class="item-title">
            <span>${getItemIcon(item.kategori, item.subType)}</span>
            <span>${escapeHtml(item.namaItem)}</span>
          </div>
          <span class="badge-tag ${tagClass}">${escapeHtml(item.kategori)}</span>
        </div>
        <div class="item-meta">
          <span>Bobot: <strong>${item.weight} WT</strong> | ${getItemEffectText(item)}</span>
          <span class="hex-addr" title="Alamat pointer Node di Heap Memori">${item.nodeAddress}</span>
        </div>
        <div class="item-actions">
          <button class="action-btn" onclick="executeAction({action: 'loot', idItem: ${item.idItem}})">
            ${canDirectEquip ? "⚡ Loot & Equip Senjata" : "📥 Ambil (Loot)"}
          </button>
        </div>
      </div>
    `;
  }).join("");
}

function renderBagItems(items, equippedWeapons) {
  const container = document.getElementById("bag-items-list");
  if (!items || items.length === 0) {
    container.innerHTML = `<div class="empty-slot">Tas ransel kosong. Ambil barang dari ground loot!</div>`;
    return;
  }

  container.innerHTML = items.map(item => {
    const tagClass = getTagClass(item.kategori);
    let actionsHtml = "";

    if (item.kategori === "Medical") {
      actionsHtml += `
        <button class="action-btn action-btn-heal" onclick="executeAction({action: 'use_med', idItem: ${item.idItem}})">
          🩹 Konsumsi (+${item.value} HP)
        </button>
      `;
    } else if (item.kategori === "Attachment") {
      // Build options for each equipped weapon
      equippedWeapons.forEach((wep, idx) => {
        actionsHtml += `
          <button class="action-btn" onclick="executeAction({action: 'equip_mod', idWeapon: ${wep.idItem}, idItem: ${item.idItem}})">
            🔧 Pasang ke ${escapeHtml(wep.namaItem)}
          </button>
        `;
      });
    } else if (item.kategori === "Weapon") {
      if (equippedWeapons.length < 2) {
        actionsHtml += `
          <button class="action-btn" onclick="executeAction({action: 'equip_weapon', idWeapon: ${item.idItem}})">
            🔫 Equip Senjata
          </button>
        `;
      }
    }

    actionsHtml += `
      <button class="action-btn action-btn-danger" onclick="executeAction({action: 'drop', idItem: ${item.idItem}})">
        🗑️ Buang (Drop)
      </button>
    `;

    return `
      <div class="item-card">
        <div class="item-top">
          <div class="item-title">
            <span>${getItemIcon(item.kategori, item.subType)}</span>
            <span>${escapeHtml(item.namaItem)}</span>
          </div>
          <span class="badge-tag ${tagClass}">${escapeHtml(item.kategori)}</span>
        </div>
        <div class="item-meta">
          <span>Bobot: <strong>${item.weight} WT</strong> | Efek: ${getItemEffectText(item)}</span>
          <span class="hex-addr" title="Heap Address Node di Doubly Linked List">${item.nodeAddress}</span>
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
  let html = "";

  for (let slot = 1; slot <= 2; slot++) {
    const wep = weapons && weapons[slot - 1];

    if (!wep) {
      html += `
        <div class="weapon-slot-card">
          <div class="weapon-header">
            <span class="badge-tag tag-ammo">SLOT SENJATA ${slot}</span>
            <span class="sub-tag">Belum ada senjata terpasang</span>
          </div>
          <div class="empty-slot">
            Kosong. Ambil senjata primer (M416, Kar98k, dsb.) dari ground loot.
          </div>
        </div>
      `;
    } else {
      const childModsHtml = wep.childMods && wep.childMods.length > 0
        ? wep.childMods.map(mod => `
            <div class="mod-row">
              <div class="mod-left">
                <span class="slot-badge">[${escapeHtml(mod.slotType)}]</span>
                <span>${escapeHtml(mod.namaItem)}</span>
              </div>
              <div style="display: flex; align-items: center; gap: 0.5rem;">
                <span class="hex-addr" style="font-size: 0.65rem;" title="Alamat Node Anak">${mod.nodeAddress}</span>
                <button class="detach-btn" onclick="executeAction({action: 'unequip_mod', idWeapon: ${wep.idItem}, slotType: '${mod.slotType}'})">
                  Lepas
                </button>
              </div>
            </div>
          `).join("")
        : `<div class="empty-slot" style="padding: 0.4rem 0;">Belum ada attachment terpasang di senjata ini.</div>`;

      html += `
        <div class="weapon-slot-card active-weapon">
          <div class="weapon-header">
            <div class="weapon-title">
              <span class="badge-tag tag-weapon">SLOT ${slot}</span>
              <span class="weapon-name">${escapeHtml(wep.namaItem)}</span>
              <span class="badge-tag tag-ammo">${escapeHtml(wep.subType)}</span>
            </div>
            <span class="hex-addr" title="Parent Node Address (Multi Linked List)">Parent: ${wep.nodeAddress}</span>
          </div>

          <div class="weapon-stats">
            <div class="stat-item">Dmg: <span class="stat-highlight">${wep.damage}</span></div>
            <div class="stat-item">Recoil: <span class="stat-highlight">${wep.currentRecoil}</span></div>
            <div class="stat-item">Mag: <span class="stat-highlight">${wep.currentMagSize} Rds</span></div>
          </div>

          <div class="child-mods-container">
            <div class="child-mods-label">ATTACHMENTS TERPASANG (CHILD MODS)</div>
            ${childModsHtml}
          </div>

          <div class="item-actions">
            <button class="action-btn action-btn-danger" style="width: 100%;" onclick="executeAction({action: 'unequip_weapon', idWeapon: ${wep.idItem}})">
              🔄 Lepas Senjata (Cascade Unequip Mods)
            </button>
          </div>
        </div>
      `;
    }
  }

  container.innerHTML = html;
}

function renderMemoryTracer(state) {
  // 1. DLL Ground Loot & Bag Items (Panel Atas)
  const dllTracer = document.getElementById("dll-tracer-display");
  let dllText = "--- [DOUBLY LINKED LIST: GROUND LOOT (AREA SEKITAR)] ---\n";
  if (!state.groundItems || state.groundItems.length === 0) {
    dllText += "NULL\n";
  } else {
    dllText += "NULL <== ";
    state.groundItems.slice(0, 5).forEach((g, idx) => {
      dllText += `[${g.nodeAddress.substring(0, 10)}: ${g.namaItem}]`;
      if (idx + 1 < Math.min(state.groundItems.length, 5)) {
        dllText += " <===> ";
      }
    });
    if (state.groundItems.length > 5) {
      dllText += ` <===> ... (+${state.groundItems.length - 5} node lainnya)`;
    }
    dllText += " ==> NULL\n";
  }

  dllText += "\n--- [DOUBLY LINKED LIST: BAG INVENTORY (ISI TAS RANSEL)] ---\n";
  if (!state.bagItems || state.bagItems.length === 0) {
    dllText += "NULL\n";
  } else {
    dllText += "NULL <== ";
    state.bagItems.slice(0, 5).forEach((b, idx) => {
      dllText += `[${b.nodeAddress.substring(0, 10)}: ${b.namaItem}]`;
      if (idx + 1 < Math.min(state.bagItems.length, 5)) {
        dllText += " <===> ";
      }
    });
    if (state.bagItems.length > 5) {
      dllText += ` <===> ... (+${state.bagItems.length - 5} node lainnya)`;
    }
    dllText += " ==> NULL\n";
  }
  dllTracer.textContent = dllText;

  // 2. MLL Weapon-Attachment Hierarchy (Panel Bawah)
  const mllTracer = document.getElementById("mll-tracer-display");
  let mllText = "--- [MULTI LINKED LIST: HIERARKI SENJATA INDUK (PARENT) & ATTACHMENT ANAK (CHILD)] ---\n";
  if (!state.equippedWeapons || state.equippedWeapons.length === 0) {
    mllText += "ListWeapon.first ──► NULL (Belum ada senjata terpasang)\n";
  } else {
    state.equippedWeapons.forEach((wep, idx) => {
      const nextWepPtr = wep.nextAddress && wep.nextAddress !== "NULL" ? wep.nextAddress.substring(0, 10) : "NULL";
      mllText += `[PARENT WEAPON ${idx + 1}: ${wep.nodeAddress}] ${wep.namaItem} [${wep.subType}] (Base Dmg: ${wep.damage} | Recoil: ${wep.currentRecoil} | Mag: ${wep.currentMagSize})\n`;
      mllText += ` │  Pointer Relasi: childMods ──► ${wep.childMods && wep.childMods.length > 0 ? wep.childMods[0].nodeAddress : "NULL"} | next ──► ${nextWepPtr}\n`;
      
      if (wep.childMods && wep.childMods.length > 0) {
        wep.childMods.forEach((mod, mIdx) => {
          const isLast = (mIdx + 1 === wep.childMods.length);
          const branch = isLast ? " └──►" : " ├──►";
          const nextModPtr = mod.nextAddress && mod.nextAddress !== "NULL" ? mod.nextAddress : "NULL";
          mllText += `${branch} [CHILD MOD ${mIdx + 1}: ${mod.nodeAddress}] Slot [${mod.slotType.padEnd(8)}] : ${mod.namaItem.padEnd(24)} (next ──► ${nextModPtr})\n`;
        });
      } else {
        mllText += ` └──► (Child List: NULL - Belum ada attachment terpasang)\n`;
      }

      if (idx + 1 < state.equippedWeapons.length) {
        mllText += ` │\n ▼ (next weapon pointer)\n`;
      } else {
        mllText += ` │\n ▼ (next weapon pointer)\nNULL\n`;
      }
    });
  }
  mllTracer.textContent = mllText;
}

function renderLogs(logs) {
  const container = document.getElementById("terminal-log");
  if (!logs) return;

  container.innerHTML = logs.slice(-20).map(line => {
    let typeClass = "INIT";
    const match = line.match(/\[([A-Z_]+)\]/);
    if (match) typeClass = match[1];
    return `<div class="log-line ${typeClass}">${escapeHtml(line)}</div>`;
  }).join("");
}

function getTagClass(kat) {
  switch (kat) {
    case "Weapon": return "tag-weapon";
    case "Attachment": return "tag-attachment";
    case "Medical": return "tag-medical";
    case "Ammo": return "tag-ammo";
    default: return "tag-ammo";
  }
}

function getItemIcon(kat, sub) {
  if (kat === "Weapon") return "🔫";
  if (kat === "Attachment") {
    if (sub === "Scope") return "🔭";
    if (sub === "Muzzle") return "🎯";
    if (sub === "Magazine") return "📦";
    if (sub === "Grip") return "✊";
    return "🔧";
  }
  if (kat === "Medical") return "🩹";
  if (kat === "Ammo") return "🟡";
  return "📦";
}

function getItemEffectText(item) {
  if (item.kategori === "Weapon") return `Base Dmg: ${item.value}`;
  if (item.kategori === "Attachment") {
    if (item.subType === "Scope") return `Zoom ${item.value}x`;
    if (item.subType === "Muzzle" || item.subType === "Grip") return `Recoil -${item.value}%`;
    if (item.subType === "Magazine") return `+${item.value} Peluru`;
    return `Mod ${item.subType}`;
  }
  if (item.kategori === "Medical") return `Heal +${item.value} HP`;
  if (item.kategori === "Ammo") return `${item.value} Butir`;
  return "-";
}

function escapeHtml(str) {
  if (!str) return "";
  return str.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;").replace(/"/g, "&quot;");
}
