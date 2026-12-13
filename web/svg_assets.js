// Tactical HUD Vector Illustrations for PUBG Inventory & Looting Manager
// Pure inline SVG assets derived directly from real C++ item/weapon/backpack states.

(function (global) {
  "use strict";

  function detectWeaponKey(name) {
    const n = String(name || "").toLowerCase();
    if (n.includes("m416")) return "m416";
    if (n.includes("kar98")) return "kar98k";
    if (n.includes("beryl") || n.includes("m762")) return "beryl";
    if (n.includes("groza")) return "groza";
    if (n.includes("awm")) return "awm";
    return "generic";
  }

  function getWeaponCaliber(key) {
    switch (key) {
      case "m416": return "5.56 MM";
      case "kar98k": return "7.62 MM";
      case "beryl": return "7.62 MM";
      case "groza": return "7.62 MM";
      case "awm": return ".300 MAG";
      default: return "PRIMARY";
    }
  }

  // Anchor coordinates (on 320x112 canvas) for live attachment overlays per weapon
  const WEAPON_ANCHORS = {
    m416:   { scope: [134, 34], muzzle: [286, 48], mag: [164, 72], grip: [216, 67] },
    kar98k: { scope: [132, 34], muzzle: [294, 46], mag: [152, 66], grip: [212, 62] },
    beryl:  { scope: [136, 33], muzzle: [284, 48], mag: [170, 74], grip: [218, 67] },
    groza:  { scope: [148, 25], muzzle: [258, 48], mag: [92, 74],  grip: [192, 68] },
    awm:    { scope: [138, 33], muzzle: [296, 47], mag: [154, 70], grip: [214, 66] },
    generic:{ scope: [136, 34], muzzle: [284, 48], mag: [164, 72], grip: [214, 67] }
  };

  function getWeaponBodyPaths(key) {
    switch (key) {
      case "m416":
        return `
          <!-- Stock & Buffer Tube -->
          <path d="M22 44 L58 44 L62 56 L30 74 L22 72 Z" fill="#232930" stroke="#B5B1A6" stroke-width="1.5"/>
          <rect x="58" y="45" width="32" height="10" rx="1" fill="#1D2228" stroke="#B5B1A6" stroke-width="1.4"/>
          <!-- Upper & Lower Receiver -->
          <path d="M90 42 L182 42 L182 62 L144 62 L134 69 L112 69 L106 60 L90 58 Z" fill="#2A3139" stroke="#EDEAE2" stroke-width="1.6"/>
          <rect x="112" y="39" width="68" height="3" fill="#6D7680"/>
          <!-- Pistol Grip & Trigger Guard -->
          <path d="M108 62 L120 62 L113 88 L99 86 Z" fill="#1D2228" stroke="#B5B1A6" stroke-width="1.5"/>
          <path d="M120 65 L142 65 L139 73 L118 73" fill="none" stroke="#B5B1A6" stroke-width="1.3"/>
          <!-- Quad-Rail Handguard -->
          <path d="M182 43 L252 43 L252 59 L182 59 Z" fill="#242B33" stroke="#EDEAE2" stroke-width="1.5"/>
          <line x1="190" y1="48" x2="244" y2="48" stroke="#6D7680" stroke-width="1.3" stroke-dasharray="6 4"/>
          <line x1="190" y1="54" x2="244" y2="54" stroke="#6D7680" stroke-width="1.3" stroke-dasharray="6 4"/>
          <!-- Barrel & Gas Block -->
          <rect x="252" y="46" width="34" height="5" fill="#2E3640" stroke="#EDEAE2" stroke-width="1.3"/>
          <path d="M254 46 L262 38 L266 38 L266 46 Z" fill="#2E3640" stroke="#B5B1A6" stroke-width="1.2"/>
          <!-- Base Mag -->
          <path d="M154 62 L174 62 L179 86 L160 88 Z" fill="#1E2329" stroke="#6D7680" stroke-width="1.3"/>
        `;
      case "kar98k":
        return `
          <!-- Classic Wooden Full Stock -->
          <path d="M18 52 L72 50 L96 47 L232 47 L236 55 L146 61 L114 63 L92 67 L22 76 Z" fill="#2E2620" stroke="#D5C8B8" stroke-width="1.5"/>
          <line x1="36" y1="57" x2="106" y2="55" stroke="#6D7680" stroke-width="1" opacity="0.6"/>
          <!-- Steel Receiver & Bolt Handle -->
          <rect x="106" y="41" width="66" height="9" rx="1" fill="#2B323A" stroke="#EDEAE2" stroke-width="1.5"/>
          <path d="M126 48 L120 60" stroke="#EDEAE2" stroke-width="2" stroke-linecap="round"/>
          <circle cx="119" cy="61" r="3" fill="#EDEAE2"/>
          <!-- Trigger Guard -->
          <path d="M116 61 L142 60 L139 70 L114 70 Z" fill="none" stroke="#B5B1A6" stroke-width="1.4"/>
          <!-- Barrel Bands & Long Barrel -->
          <rect x="196" y="45" width="7" height="12" fill="#2B323A" stroke="#B5B1A6" stroke-width="1.2"/>
          <rect x="230" y="44" width="64" height="4.5" fill="#2B323A" stroke="#EDEAE2" stroke-width="1.4"/>
          <line x1="236" y1="52" x2="278" y2="52" stroke="#6D7680" stroke-width="1.2"/>
          <!-- Hooded Front Sight -->
          <path d="M284 44 L288 37 L292 44" fill="none" stroke="#EDEAE2" stroke-width="1.3"/>
        `;
      case "beryl":
        return `
          <!-- Skeleton Tactical Stock -->
          <path d="M22 45 L88 45 L88 57 L24 72 Z" fill="#22272D" stroke="#B5B1A6" stroke-width="1.5"/>
          <path d="M34 52 L74 51 L74 56 L36 63 Z" fill="#14181D" stroke="#6D7680" stroke-width="1"/>
          <!-- Stamped AK Receiver -->
          <path d="M88 42 L182 42 L182 61 L108 61 L88 58 Z" fill="#2A3139" stroke="#EDEAE2" stroke-width="1.6"/>
          <line x1="104" y1="47" x2="172" y2="47" stroke="#6D7680" stroke-width="1.3"/>
          <!-- Pistol Grip & Trigger -->
          <path d="M104 61 L117 61 L110 88 L96 86 Z" fill="#1C2127" stroke="#B5B1A6" stroke-width="1.5"/>
          <path d="M118 63 L140 63 L137 71 L116 71" fill="none" stroke="#B5B1A6" stroke-width="1.3"/>
          <!-- Handguard & Gas Tube -->
          <rect x="182" y="47" width="56" height="13" rx="1" fill="#242B33" stroke="#EDEAE2" stroke-width="1.5"/>
          <path d="M182 42 L236 42 L242 47 L182 47 Z" fill="#1F252C" stroke="#B5B1A6" stroke-width="1.3"/>
          <!-- Barrel & Front Sight -->
          <rect x="238" y="46" width="46" height="5" fill="#2E3640" stroke="#EDEAE2" stroke-width="1.4"/>
          <path d="M268 46 L273 36 L278 46 Z" fill="#2E3640" stroke="#B5B1A6" stroke-width="1.2"/>
          <!-- Curved 7.62 Banana Mag -->
          <path d="M156 61 L176 61 Q186 78 192 92 L173 95 Q165 80 156 61 Z" fill="#1E2329" stroke="#6D7680" stroke-width="1.4"/>
        `;
      case "groza":
        return `
          <!-- Bullpup Rear Receiver & Buttpad -->
          <path d="M50 42 L188 42 L196 58 L164 62 L50 62 Z" fill="#2A3139" stroke="#EDEAE2" stroke-width="1.6"/>
          <rect x="44" y="42" width="7" height="24" rx="1" fill="#1D2228" stroke="#B5B1A6" stroke-width="1.4"/>
          <!-- Carry Handle Sight Bridge -->
          <path d="M98 42 L110 29 L186 29 L194 42" fill="none" stroke="#EDEAE2" stroke-width="2.2"/>
          <line x1="112" y1="34" x2="184" y2="34" stroke="#6D7680" stroke-width="1.2"/>
          <!-- Forward Pistol Grip -->
          <path d="M148 62 L161 62 L155 88 L141 86 Z" fill="#1D2228" stroke="#B5B1A6" stroke-width="1.5"/>
          <path d="M162 63 L184 63 L180 72 L160 72" fill="none" stroke="#B5B1A6" stroke-width="1.3"/>
          <!-- Short Barrel -->
          <rect x="194" y="45" width="64" height="6" fill="#2E3640" stroke="#EDEAE2" stroke-width="1.4"/>
          <!-- Rear Bullpup Curved Mag -->
          <path d="M84 62 L104 62 Q112 79 116 93 L97 95 Q90 80 84 62 Z" fill="#1E2329" stroke="#6D7680" stroke-width="1.4"/>
        `;
      case "awm":
        return `
          <!-- Precision Thumbhole Chassis Stock -->
          <path d="M18 45 L88 45 L100 62 L24 76 L18 72 Z" fill="#253028" stroke="#EDEAE2" stroke-width="1.5"/>
          <path d="M36 53 L76 53 L76 62 L38 66 Z" fill="#14181D" stroke="#6D7680" stroke-width="1.2"/>
          <rect x="34" y="40" width="34" height="5" rx="1" fill="#1D2228" stroke="#B5B1A6" stroke-width="1.2"/>
          <!-- Heavy Match Receiver & Bolt -->
          <path d="M88 41 L188 41 L194 59 L100 62 L88 56 Z" fill="#2A352D" stroke="#EDEAE2" stroke-width="1.6"/>
          <path d="M114 47 L109 58" stroke="#EDEAE2" stroke-width="2" stroke-linecap="round"/>
          <circle cx="108" cy="59" r="3" fill="#EDEAE2"/>
          <!-- Trigger Guard & Box Mag -->
          <path d="M110 61 L134 61 L131 70 L108 70" fill="none" stroke="#B5B1A6" stroke-width="1.3"/>
          <rect x="142" y="60" width="24" height="22" rx="1" fill="#1E2329" stroke="#6D7680" stroke-width="1.4"/>
          <!-- Forend & Fluted Long Barrel -->
          <rect x="188" y="45" width="46" height="12" rx="1" fill="#253028" stroke="#B5B1A6" stroke-width="1.4"/>
          <rect x="234" y="45" width="62" height="5" fill="#2E3640" stroke="#EDEAE2" stroke-width="1.4"/>
          <line x1="240" y1="47.5" x2="290" y2="47.5" stroke="#6D7680" stroke-width="1"/>
        `;
      default:
        return `
          <path d="M24 45 L86 45 L92 58 L28 73 Z" fill="#232930" stroke="#B5B1A6" stroke-width="1.5"/>
          <rect x="86" y="42" width="150" height="18" rx="2" fill="#2A3139" stroke="#EDEAE2" stroke-width="1.5"/>
          <path d="M108 60 L121 60 L114 86 L100 84 Z" fill="#1D2228" stroke="#B5B1A6" stroke-width="1.5"/>
          <rect x="236" y="46" width="48" height="5" fill="#2E3640" stroke="#EDEAE2" stroke-width="1.4"/>
          <rect x="152" y="60" width="22" height="24" fill="#1E2329" stroke="#6D7680" stroke-width="1.3"/>
        `;
    }
  }

  function renderMountedScope(x, y, mod) {
    if (!mod) {
      return `
        <g opacity="0.55">
          <rect x="${x - 14}" y="${y - 14}" width="28" height="11" rx="1.5" fill="none" stroke="#6D7680" stroke-width="1" stroke-dasharray="3 2"/>
          <line x1="${x}" y1="${y - 3}" x2="${x}" y2="${y + 4}" stroke="#6D7680" stroke-width="1" stroke-dasharray="2 2"/>
        </g>
      `;
    }
    const name = String(mod.namaItem || "").toLowerCase();
    if (name.includes("8x")) {
      return `
        <g>
          <path d="M${x - 24} ${y - 12} L${x + 14} ${y - 12} L${x + 26} ${y - 15} L${x + 26} ${y - 1} L${x + 14} ${y - 4} L${x - 24} ${y - 4} Z" fill="#2A2210" stroke="#F2A900" stroke-width="1.6"/>
          <rect x="${x - 4}" y="${y - 15}" width="7" height="4" fill="#F2A900"/>
          <rect x="${x - 14}" y="${y - 4}" width="4" height="7" fill="#F2A900"/>
          <rect x="${x + 8}" y="${y - 4}" width="4" height="7" fill="#F2A900"/>
        </g>
      `;
    }
    if (name.includes("red dot")) {
      return `
        <g>
          <path d="M${x - 10} ${y - 3} L${x - 10} ${y - 14} L${x + 10} ${y - 14} L${x + 10} ${y - 3} Z" fill="#2A2210" stroke="#F2A900" stroke-width="1.6"/>
          <circle cx="${x}" cy="${y - 9}" r="2" fill="#FF857D"/>
          <rect x="${x - 12}" y="${y - 3}" width="24" height="4" fill="#F2A900"/>
        </g>
      `;
    }
    // 4x ACOG / generic scope
    return `
      <g>
        <path d="M${x - 18} ${y - 13} L${x + 16} ${y - 14} L${x + 18} ${y - 3} L${x - 16} ${y - 4} Z" fill="#2A2210" stroke="#F2A900" stroke-width="1.6"/>
        <rect x="${x - 6}" y="${y - 16}" width="12" height="3" rx="1" fill="#F2A900"/>
        <rect x="${x - 10}" y="${y - 4}" width="20" height="5" fill="#F2A900"/>
      </g>
    `;
  }

  function renderMountedMuzzle(x, y, mod) {
    if (!mod) {
      return `
        <g opacity="0.55">
          <rect x="${x}" y="${y - 4}" width="14" height="8" rx="1" fill="none" stroke="#6D7680" stroke-width="1" stroke-dasharray="3 2"/>
        </g>
      `;
    }
    const name = String(mod.namaItem || "").toLowerCase();
    if (name.includes("suppressor")) {
      return `
        <g>
          <rect x="${x}" y="${y - 4}" width="20" height="8" rx="1.5" fill="#2A2210" stroke="#F2A900" stroke-width="1.6"/>
          <line x1="${x + 6}" y1="${y - 4}" x2="${x + 6}" y2="${y + 4}" stroke="#F2A900" stroke-width="1"/>
          <line x1="${x + 13}" y1="${y - 4}" x2="${x + 13}" y2="${y + 4}" stroke="#F2A900" stroke-width="1"/>
        </g>
      `;
    }
    // Compensator
    return `
      <g>
        <path d="M${x} ${y - 4.5} L${x + 15} ${y - 4.5} L${x + 17} ${y - 2} L${x + 17} ${y + 2} L${x + 15} ${y + 4.5} L${x} ${y + 4.5} Z" fill="#2A2210" stroke="#F2A900" stroke-width="1.6"/>
        <line x1="${x + 5}" y1="${y - 3}" x2="${x + 5}" y2="${y + 3}" stroke="#F2A900" stroke-width="1.3"/>
        <line x1="${x + 10}" y1="${y - 3}" x2="${x + 10}" y2="${y + 3}" stroke="#F2A900" stroke-width="1.3"/>
      </g>
    `;
  }

  function renderMountedMag(x, y, mod) {
    if (!mod) return "";
    return `
      <g>
        <path d="M${x - 10} ${y - 10} L${x + 10} ${y - 10} L${x + 16} ${y + 22} L${x - 3} ${y + 25} Z" fill="#2A2210" stroke="#F2A900" stroke-width="1.7"/>
        <path d="M${x + 1} ${y + 24} Q${x + 7} ${y + 31} ${x + 13} ${y + 23}" fill="none" stroke="#F2A900" stroke-width="1.6"/>
        <line x1="${x - 5}" y1="${y + 4}" x2="${x + 11}" y2="${y + 2}" stroke="#F2A900" stroke-width="1.1"/>
      </g>
    `;
  }

  function renderMountedGrip(x, y, mod) {
    if (!mod) {
      return `
        <g opacity="0.55">
          <rect x="${x - 5}" y="${y - 4}" width="10" height="16" rx="1" fill="none" stroke="#6D7680" stroke-width="1" stroke-dasharray="3 2"/>
        </g>
      `;
    }
    return `
      <g>
        <rect x="${x - 7}" y="${y - 6}" width="14" height="4" fill="#F2A900"/>
        <path d="M${x - 4.5} ${y - 2} L${x + 4.5} ${y - 2} L${x + 3.5} ${y + 20} L${x - 3.5} ${y + 20} Z" fill="#2A2210" stroke="#F2A900" stroke-width="1.6"/>
        <line x1="${x - 3.5}" y1="${y + 5}" x2="${x + 3.5}" y2="${y + 5}" stroke="#F2A900" stroke-width="1"/>
        <line x1="${x - 3.5}" y1="${y + 11}" x2="${x + 3.5}" y2="${y + 11}" stroke="#F2A900" stroke-width="1"/>
      </g>
    `;
  }

  function getWeaponBaySvg(weaponName, subType, childMods) {
    const key = detectWeaponKey(weaponName);
    const anchors = WEAPON_ANCHORS[key] || WEAPON_ANCHORS.generic;
    const modsBySlot = {};
    (childMods || []).forEach((m) => {
      if (m && m.slotType) modsBySlot[m.slotType] = m;
    });

    const caliber = getWeaponCaliber(key);
    const typeLabel = String(subType || "WEAPON").toUpperCase();

    return `
      <svg class="weapon-bay-svg" viewBox="0 0 320 112" width="320" height="112" aria-hidden="true" focusable="false">
        <!-- Tactical Corner Reticles -->
        <path d="M6 16 L6 6 L16 6 M304 6 L314 6 L314 16 M6 96 L6 106 L16 106 M304 106 L314 106 L314 96" fill="none" stroke="#6D7680" stroke-width="1.2"/>
        <line x1="16" y1="53" x2="304" y2="53" stroke="#2D343C" stroke-width="1" stroke-dasharray="4 6"/>
        <!-- Caliber & Class Stencil -->
        <text x="14" y="21" fill="#B5B1A6" font-family="IBM Plex Mono, monospace" font-size="9" font-weight="600">${caliber} / ${typeLabel}</text>
        <text x="306" y="21" text-anchor="end" fill="#8AD0EE" font-family="IBM Plex Mono, monospace" font-size="9" font-weight="600">${Object.keys(modsBySlot).length}/4 MODS</text>
        <!-- Weapon Body -->
        ${getWeaponBodyPaths(key)}
        <!-- Live Multi Linked List Attachment Overlays -->
        ${renderMountedMag(anchors.mag[0], anchors.mag[1], modsBySlot.Magazine)}
        ${renderMountedGrip(anchors.grip[0], anchors.grip[1], modsBySlot.Grip)}
        ${renderMountedScope(anchors.scope[0], anchors.scope[1], modsBySlot.Scope)}
        ${renderMountedMuzzle(anchors.muzzle[0], anchors.muzzle[1], modsBySlot.Muzzle)}
      </svg>
    `;
  }

  function getEmptyWeaponSlotSvg(slotNumber) {
    return `
      <svg class="weapon-bay-svg is-empty-bay" viewBox="0 0 320 88" width="320" height="88" aria-hidden="true" focusable="false">
        <path d="M6 16 L6 6 L16 6 M304 6 L314 6 L314 16 M6 72 L6 82 L16 82 M304 82 L314 82 L314 72" fill="none" stroke="#6D7680" stroke-width="1.2"/>
        <!-- Ghosted Tactical Rifle Rack Outline -->
        <path d="M44 40 L98 40 L102 36 L196 36 L202 41 L268 41 L268 46 L202 46 L196 52 L168 52 L173 70 L158 72 L152 52 L124 52 L117 70 L105 68 L110 52 L88 52 L48 63 L44 60 Z" fill="none" stroke="#6D7680" stroke-width="1.3" stroke-dasharray="5 4" opacity="0.7"/>
        <text x="160" y="22" text-anchor="middle" fill="#B5B1A6" font-family="IBM Plex Mono, monospace" font-size="9" font-weight="600">PRIMARY WEAPON SLOT 0${slotNumber} - KOSONG (NULL)</text>
      </svg>
    `;
  }

  function getItemIconSvg(item) {
    const cat = String(item.kategori || "");
    const sub = String(item.subType || "");
    const name = String(item.namaItem || "").toLowerCase();

    if (cat === "Weapon") {
      const key = detectWeaponKey(item.namaItem);
      return `
        <svg class="item-thumb-svg" viewBox="0 0 320 112" width="56" height="40" aria-hidden="true" focusable="false">
          ${getWeaponBodyPaths(key)}
          <rect x="112" y="39" width="64" height="3" fill="#F2A900"/>
        </svg>
      `;
    }

    if (cat === "Attachment") {
      if (sub === "Scope" || name.includes("scope") || name.includes("red dot")) {
        if (name.includes("red dot")) {
          return `
            <svg class="item-thumb-svg" viewBox="0 0 56 40" width="56" height="40" aria-hidden="true" focusable="false">
              <rect x="14" y="27" width="28" height="5" rx="1" fill="#F2A900"/>
              <path d="M18 27 L18 11 L38 11 L38 27" fill="#1D2228" stroke="#EDEAE2" stroke-width="2"/>
              <line x1="28" y1="14" x2="28" y2="24" stroke="#6D7680" stroke-width="1"/>
              <line x1="22" y1="19" x2="34" y2="19" stroke="#6D7680" stroke-width="1"/>
              <circle cx="28" cy="19" r="2.3" fill="#FF857D"/>
            </svg>
          `;
        }
        if (name.includes("8x")) {
          return `
            <svg class="item-thumb-svg" viewBox="0 0 56 40" width="56" height="40" aria-hidden="true" focusable="false">
              <path d="M6 15 L36 15 L48 11 L48 27 L36 23 L6 23 Z" fill="#232A32" stroke="#EDEAE2" stroke-width="1.6"/>
              <rect x="22" y="10" width="6" height="5" fill="#F2A900"/>
              <rect x="14" y="23" width="4" height="7" fill="#F2A900"/>
              <rect x="30" y="23" width="4" height="7" fill="#F2A900"/>
              <line x1="48" y1="13" x2="48" y2="25" stroke="#8AD0EE" stroke-width="2"/>
            </svg>
          `;
        }
        // 4x ACOG
        return `
          <svg class="item-thumb-svg" viewBox="0 0 56 40" width="56" height="40" aria-hidden="true" focusable="false">
            <path d="M10 13 L42 11 L44 25 L12 24 Z" fill="#232A32" stroke="#EDEAE2" stroke-width="1.6"/>
            <rect x="21" y="8" width="12" height="4" rx="1" fill="#F2A900"/>
            <rect x="18" y="24" width="18" height="6" rx="1" fill="#F2A900"/>
            <circle cx="40" cy="18" r="2.5" fill="#8AD0EE"/>
          </svg>
        `;
      }

      if (sub === "Muzzle" || name.includes("suppressor") || name.includes("compensator")) {
        if (name.includes("suppressor")) {
          return `
            <svg class="item-thumb-svg" viewBox="0 0 56 40" width="56" height="40" aria-hidden="true" focusable="false">
              <rect x="8" y="16" width="8" height="8" fill="#6D7680"/>
              <rect x="15" y="13" width="33" height="14" rx="2" fill="#232A32" stroke="#EDEAE2" stroke-width="1.6"/>
              <line x1="25" y1="13" x2="25" y2="27" stroke="#F2A900" stroke-width="1.5"/>
              <line x1="36" y1="13" x2="36" y2="27" stroke="#F2A900" stroke-width="1.5"/>
            </svg>
          `;
        }
        return `
          <svg class="item-thumb-svg" viewBox="0 0 56 40" width="56" height="40" aria-hidden="true" focusable="false">
            <path d="M10 15 L44 14 L46 18 L46 22 L44 26 L10 25 Z" fill="#232A32" stroke="#EDEAE2" stroke-width="1.6"/>
            <rect x="18" y="16" width="5" height="8" rx="1" fill="#F2A900"/>
            <rect x="27" y="16" width="5" height="8" rx="1" fill="#F2A900"/>
            <rect x="36" y="16" width="5" height="8" rx="1" fill="#F2A900"/>
          </svg>
        `;
      }

      if (sub === "Magazine" || name.includes("mag")) {
        return `
          <svg class="item-thumb-svg" viewBox="0 0 56 40" width="56" height="40" aria-hidden="true" focusable="false">
            <path d="M19 6 L34 6 Q38 19 42 30 L27 33 Q22 21 19 6 Z" fill="#232A32" stroke="#EDEAE2" stroke-width="1.6"/>
            <line x1="23" y1="14" x2="35" y2="13" stroke="#F2A900" stroke-width="1.4"/>
            <line x1="26" y1="21" x2="38" y2="20" stroke="#F2A900" stroke-width="1.4"/>
            <path d="M29 33 Q35 38 40 31" fill="none" stroke="#F2A900" stroke-width="1.8"/>
          </svg>
        `;
      }

      // Grip
      return `
        <svg class="item-thumb-svg" viewBox="0 0 56 40" width="56" height="40" aria-hidden="true" focusable="false">
          <rect x="18" y="7" width="20" height="5" rx="1" fill="#F2A900"/>
          <path d="M23 12 L33 12 L31.5 34 L24.5 34 Z" fill="#232A32" stroke="#EDEAE2" stroke-width="1.6"/>
          <line x1="24" y1="18" x2="32" y2="18" stroke="#6D7680" stroke-width="1.3"/>
          <line x1="24.5" y1="23" x2="31.5" y2="23" stroke="#6D7680" stroke-width="1.3"/>
          <line x1="25" y1="28" x2="31" y2="28" stroke="#6D7680" stroke-width="1.3"/>
        </svg>
      `;
    }

    if (cat === "Medical") {
      if (name.includes("syringe") || name.includes("adrenaline")) {
        return `
          <svg class="item-thumb-svg" viewBox="0 0 56 40" width="56" height="40" aria-hidden="true" focusable="false">
            <line x1="10" y1="30" x2="18" y2="22" stroke="#EDEAE2" stroke-width="1.6"/>
            <path d="M16 20 L32 8 L39 15 L23 27 Z" fill="#122118" stroke="#7BD894" stroke-width="1.6"/>
            <line x1="35" y1="11" x2="43" y2="5" stroke="#EDEAE2" stroke-width="2"/>
            <line x1="40" y1="3" x2="46" y2="9" stroke="#EDEAE2" stroke-width="2"/>
          </svg>
        `;
      }
      if (name.includes("painkiller")) {
        return `
          <svg class="item-thumb-svg" viewBox="0 0 56 40" width="56" height="40" aria-hidden="true" focusable="false">
            <rect x="21" y="6" width="14" height="5" rx="1" fill="#EDEAE2"/>
            <rect x="18" y="11" width="20" height="23" rx="3" fill="#232A32" stroke="#7BD894" stroke-width="1.6"/>
            <rect x="20" y="17" width="16" height="9" fill="#122118"/>
            <line x1="28" y1="19" x2="28" y2="24" stroke="#7BD894" stroke-width="1.6"/>
            <line x1="25.5" y1="21.5" x2="30.5" y2="21.5" stroke="#7BD894" stroke-width="1.6"/>
          </svg>
        `;
      }
      if (name.includes("bandage")) {
        return `
          <svg class="item-thumb-svg" viewBox="0 0 56 40" width="56" height="40" aria-hidden="true" focusable="false">
            <ellipse cx="24" cy="20" rx="10" ry="12" fill="#232A32" stroke="#EDEAE2" stroke-width="1.6"/>
            <ellipse cx="24" cy="20" rx="4.5" ry="5.5" fill="#122118" stroke="#7BD894" stroke-width="1.3"/>
            <path d="M24 32 L44 32 L44 25 L33 25" fill="#232A32" stroke="#EDEAE2" stroke-width="1.5"/>
          </svg>
        `;
      }
      // First Aid Kit / Medkit
      return `
        <svg class="item-thumb-svg" viewBox="0 0 56 40" width="56" height="40" aria-hidden="true" focusable="false">
          <path d="M22 11 L22 7 L34 7 L34 11" fill="none" stroke="#EDEAE2" stroke-width="1.6"/>
          <rect x="11" y="11" width="34" height="23" rx="2.5" fill="#122118" stroke="#7BD894" stroke-width="1.7"/>
          <rect x="26" y="16" width="4" height="13" fill="#7BD894"/>
          <rect x="21.5" y="20.5" width="13" height="4" fill="#7BD894"/>
        </svg>
      `;
    }

    if (cat === "Ammo") {
      let cal = "AMMO";
      if (name.includes("5.56")) cal = "5.56";
      else if (name.includes("7.62")) cal = "7.62";
      else if (name.includes(".300")) cal = ".300";

      return `
        <svg class="item-thumb-svg" viewBox="0 0 56 40" width="56" height="40" aria-hidden="true" focusable="false">
          <path d="M12 12 L14 6 L16 12 L16 26 L12 26 Z" fill="#232A32" stroke="#F2A900" stroke-width="1.3"/>
          <path d="M20 12 L22 6 L24 12 L24 26 L20 26 Z" fill="#232A32" stroke="#F2A900" stroke-width="1.3"/>
          <path d="M28 12 L30 6 L32 12 L32 26 L28 26 Z" fill="#232A32" stroke="#F2A900" stroke-width="1.3"/>
          <text x="44" y="21" text-anchor="middle" fill="#EDEAE2" font-family="IBM Plex Mono, monospace" font-size="9" font-weight="700">${cal}</text>
          <line x1="10" y1="30" x2="48" y2="30" stroke="#6D7680" stroke-width="1.4"/>
        </svg>
      `;
    }

    return `
      <svg class="item-thumb-svg" viewBox="0 0 56 40" width="56" height="40" aria-hidden="true" focusable="false">
        <rect x="14" y="8" width="28" height="24" rx="2" fill="#232A32" stroke="#B5B1A6" stroke-width="1.5"/>
        <line x1="14" y1="16" x2="42" y2="16" stroke="#6D7680" stroke-width="1.2"/>
      </svg>
    `;
  }

  function getSlotMiniIconSvg(slotType, isActive) {
    const stroke = isActive ? "#F2A900" : "#8E98A3";
    switch (slotType) {
      case "Scope":
        return `
          <svg class="slot-mini-svg" viewBox="0 0 24 20" width="20" height="16" aria-hidden="true" focusable="false">
            <circle cx="12" cy="10" r="6.5" fill="none" stroke="${stroke}" stroke-width="1.6"/>
            <line x1="12" y1="2" x2="12" y2="6" stroke="${stroke}" stroke-width="1.4"/>
            <line x1="12" y1="14" x2="12" y2="18" stroke="${stroke}" stroke-width="1.4"/>
            <line x1="4" y1="10" x2="8" y2="10" stroke="${stroke}" stroke-width="1.4"/>
            <line x1="16" y1="10" x2="20" y2="10" stroke="${stroke}" stroke-width="1.4"/>
          </svg>
        `;
      case "Muzzle":
        return `
          <svg class="slot-mini-svg" viewBox="0 0 24 20" width="20" height="16" aria-hidden="true" focusable="false">
            <rect x="3" y="6.5" width="18" height="7" rx="1.2" fill="none" stroke="${stroke}" stroke-width="1.6"/>
            <line x1="9" y1="6.5" x2="9" y2="13.5" stroke="${stroke}" stroke-width="1.4"/>
            <line x1="15" y1="6.5" x2="15" y2="13.5" stroke="${stroke}" stroke-width="1.4"/>
          </svg>
        `;
      case "Magazine":
        return `
          <svg class="slot-mini-svg" viewBox="0 0 24 20" width="20" height="16" aria-hidden="true" focusable="false">
            <path d="M8 3 L15 3 Q17 10 19 16 L12 17.5 Q10 11 8 3 Z" fill="none" stroke="${stroke}" stroke-width="1.6"/>
            <line x1="10" y1="9" x2="16" y2="8.5" stroke="${stroke}" stroke-width="1.2"/>
          </svg>
        `;
      default: // Grip
        return `
          <svg class="slot-mini-svg" viewBox="0 0 24 20" width="20" height="16" aria-hidden="true" focusable="false">
            <rect x="6" y="3" width="12" height="3" fill="${stroke}"/>
            <path d="M9.5 6 L14.5 6 L13.8 17.5 L10.2 17.5 Z" fill="none" stroke="${stroke}" stroke-width="1.6"/>
          </svg>
        `;
    }
  }

  function getBackpackSvg(level) {
    const lv = Math.max(0, Math.min(3, Number(level) || 0));
    if (lv === 0) {
      return `
        <svg class="backpack-svg" viewBox="0 0 56 56" width="48" height="48" aria-hidden="true" focusable="false">
          <rect x="14" y="16" width="28" height="28" rx="4" fill="#14181D" stroke="#6D7680" stroke-width="1.6" stroke-dasharray="4 3"/>
          <path d="M22 16 L22 12 C22 10 34 10 34 12 L34 16" fill="none" stroke="#6D7680" stroke-width="1.6"/>
          <text x="28" y="34" text-anchor="middle" fill="#B5B1A6" font-family="IBM Plex Mono, monospace" font-size="10" font-weight="700">LV.0</text>
        </svg>
      `;
    }
    if (lv === 1) {
      return `
        <svg class="backpack-svg" viewBox="0 0 56 56" width="48" height="48" aria-hidden="true" focusable="false">
          <path d="M22 13 L22 9 C22 7 34 7 34 9 L34 13" fill="none" stroke="#B5B1A6" stroke-width="1.8"/>
          <rect x="14" y="13" width="28" height="34" rx="5" fill="#20262D" stroke="#EDEAE2" stroke-width="1.7"/>
          <rect x="18" y="29" width="20" height="13" rx="2" fill="#14181D" stroke="#B5B1A6" stroke-width="1.4"/>
          <text x="28" y="24" text-anchor="middle" fill="#EDEAE2" font-family="IBM Plex Mono, monospace" font-size="9" font-weight="700">LV.1</text>
        </svg>
      `;
    }
    if (lv === 2) {
      return `
        <svg class="backpack-svg" viewBox="0 0 56 56" width="48" height="48" aria-hidden="true" focusable="false">
          <path d="M21 12 L21 8 C21 6 35 6 35 8 L35 12" fill="none" stroke="#F2A900" stroke-width="1.8"/>
          <rect x="8" y="22" width="5" height="18" rx="1.5" fill="#1B2026" stroke="#B5B1A6" stroke-width="1.3"/>
          <rect x="43" y="22" width="5" height="18" rx="1.5" fill="#1B2026" stroke="#B5B1A6" stroke-width="1.3"/>
          <rect x="13" y="12" width="30" height="36" rx="4" fill="#232B33" stroke="#EDEAE2" stroke-width="1.7"/>
          <path d="M13 22 L43 22" stroke="#F2A900" stroke-width="1.5"/>
          <rect x="18" y="28" width="20" height="14" rx="2" fill="#14181D" stroke="#B5B1A6" stroke-width="1.3"/>
          <text x="28" y="38" text-anchor="middle" fill="#F2A900" font-family="IBM Plex Mono, monospace" font-size="9" font-weight="700">LV.2</text>
        </svg>
      `;
    }
    // Level 3 Tactical Armored Pack
    return `
      <svg class="backpack-svg" viewBox="0 0 56 56" width="48" height="48" aria-hidden="true" focusable="false">
        <path d="M20 11 L20 7 C20 5 36 5 36 7 L36 11" fill="none" stroke="#F2A900" stroke-width="2"/>
        <rect x="6" y="18" width="6" height="24" rx="1.5" fill="#232A32" stroke="#F2A900" stroke-width="1.4"/>
        <rect x="44" y="18" width="6" height="24" rx="1.5" fill="#232A32" stroke="#F2A900" stroke-width="1.4"/>
        <path d="M12 15 L16 11 L40 11 L44 15 L44 47 L12 47 Z" fill="#262E37" stroke="#F2A900" stroke-width="1.8"/>
        <line x1="17" y1="20" x2="39" y2="20" stroke="#B5B1A6" stroke-width="1.4" stroke-dasharray="5 3"/>
        <line x1="17" y1="25" x2="39" y2="25" stroke="#B5B1A6" stroke-width="1.4" stroke-dasharray="5 3"/>
        <rect x="17" y="30" width="22" height="13" rx="1.5" fill="#14181D" stroke="#F2A900" stroke-width="1.3"/>
        <text x="28" y="40" text-anchor="middle" fill="#F2A900" font-family="IBM Plex Mono, monospace" font-size="9.5" font-weight="700">LV.3</text>
      </svg>
    `;
  }

  function getSurvivorHelmetSvg() {
    return `
      <svg class="helmet-svg" viewBox="0 0 56 56" width="44" height="44" aria-hidden="true" focusable="false">
        <!-- Iconic PUBG Level 3 Spetsnaz Helmet Silhouette -->
        <path d="M12 29 C12 15 19 9 28 9 C37 9 44 15 44 29 L45 41 L38 46 L18 46 L11 41 Z" fill="#232A32" stroke="#F2A900" stroke-width="1.8"/>
        <!-- Armored Visor Plate -->
        <path d="M15 24 L41 24 L42 39 L36 43 L20 43 L14 39 Z" fill="#14181D" stroke="#EDEAE2" stroke-width="1.4"/>
        <!-- Horizontal Eye Slit -->
        <rect x="18" y="29" width="20" height="4.5" rx="1" fill="#F2A900"/>
        <!-- Visor Bolts -->
        <circle cx="15" cy="26" r="1.4" fill="#B5B1A6"/>
        <circle cx="41" cy="26" r="1.4" fill="#B5B1A6"/>
      </svg>
    `;
  }

  global.PubgSvg = {
    getWeaponBaySvg,
    getEmptyWeaponSlotSvg,
    getItemIconSvg,
    getSlotMiniIconSvg,
    getBackpackSvg,
    getSurvivorHelmetSvg
  };
})(window);
