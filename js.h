#pragma once

#include <string>

inline const std::string js_content = R"JS(
const byId = (id) => document.getElementById(id);

let allRoadsData = [];

// Helper to sanitize strings inserted into HTML
function escapeHtml(str) {
  if (!str) return "";
  return String(str)
    .replace(/&/g, "&amp;")
    .replace(/</g, "&lt;")
    .replace(/>/g, "&gt;")
    .replace(/"/g, "&quot;")
    .replace(/'/g, "&#039;");
}

// Activity Feed Logger
function logActivity(type, title, detail) {
  const feed = byId("activity-feed");
  if (!feed) return;

  const now = new Date();
  const timeStr = now.toLocaleTimeString([], { hour: '2-digit', minute: '2-digit', second: '2-digit' });

  const item = document.createElement("div");
  item.className = "activity-item";

  let iconSvg = "";
  if (type === "route") {
    iconSvg = `<svg width="12" height="12" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5"><polygon points="3 11 22 2 13 21 11 13 3 11"></polygon></svg>`;
  } else if (type === "request") {
    iconSvg = `<svg width="12" height="12" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5"><line x1="12" y1="5" x2="12" y2="19"></line><line x1="5" y1="12" x2="19" y2="12"></line></svg>`;
  } else if (type === "dispatch") {
    iconSvg = `<svg width="12" height="12" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5"><polygon points="13 2 3 14 12 14 11 22 21 10 12 10 13 2"></polygon></svg>`;
  } else {
    iconSvg = `<svg width="12" height="12" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5"><polyline points="20 6 9 17 4 12"></polyline></svg>`;
  }

  item.innerHTML = `
    <div class="activity-badge ${type}">${iconSvg}</div>
    <div class="activity-content">
      <strong>${escapeHtml(title)}</strong> &middot; ${escapeHtml(detail)}
    </div>
    <div class="activity-time">${timeStr}</div>
  `;

  feed.prepend(item);
  while (feed.children.length > 20) {
    feed.removeChild(feed.lastChild);
  }
}

// Tab Switching System
const tabTitles = {
  dashboard: "System Dashboard",
  route: "Point-to-Point Route Planner",
  requests: "Emergency Call Intake & Triage",
  dispatch: "Response Dispatch Operations",
  topology: "Road Network Topology"
};

function switchTab(tabId) {
  if (!tabTitles[tabId]) tabId = "dashboard";

  // Update nav items
  document.querySelectorAll(".nav-item").forEach((item) => {
    item.classList.toggle("active", item.dataset.tab === tabId);
  });

  // Update tab panes
  document.querySelectorAll(".tab-pane").forEach((pane) => {
    pane.classList.toggle("active", pane.id === `tab-${tabId}`);
  });

  // Update header titles
  const titleEl = byId("current-tab-title");
  const crumbEl = byId("current-tab-crumb");
  if (titleEl) titleEl.textContent = tabTitles[tabId];
  if (crumbEl) {
    const rawName = tabId.charAt(0).toUpperCase() + tabId.slice(1);
    crumbEl.textContent = rawName;
  }

  // Update URL hash without jumping
  if (window.location.hash !== `#${tabId}`) {
    history.replaceState(null, null, `#${tabId}`);
  }

  // Close mobile sidebar if open
  const sidebar = byId("app-sidebar");
  if (sidebar) sidebar.classList.remove("open");
}
window.switchTab = switchTab;

// Bind Nav Items
document.querySelectorAll(".nav-item").forEach((item) => {
  item.addEventListener("click", () => switchTab(item.dataset.tab));
});

// Mobile Sidebar Toggle
const mobileToggle = byId("mobile-toggle");
if (mobileToggle) {
  mobileToggle.addEventListener("click", () => {
    const sidebar = byId("app-sidebar");
    if (sidebar) sidebar.classList.toggle("open");
  });
}

// Live Clock in Header
function updateClock() {
  const clockEl = byId("live-clock");
  if (!clockEl) return;
  const now = new Date();
  clockEl.textContent = now.toLocaleTimeString([], { hour: '2-digit', minute: '2-digit', second: '2-digit' });
}
setInterval(updateClock, 1000);
updateClock();

// API Communicator
async function api(path, options = {}) {
  const response = await fetch(path, {
    ...options,
    headers: { "Content-Type": "application/json", ...(options.headers || {}) }
  });
  const payload = await response.json();
  if (!response.ok || payload.ok === false) {
    throw new Error(payload.message || "The local server could not complete that action.");
  }
  return payload;
}

function showMessage(target, message, error = false) {
  target.textContent = message;
  target.className = `message show ${error ? "error" : ""}`;
  setTimeout(() => {
    if (target.textContent === message) {
      target.classList.remove("show");
    }
  }, 6000);
}

async function refreshSummary() {
  try {
    const state = await api("/api/state");
    byId("location-count").textContent = state.locations;
    byId("road-count").textContent = state.roads;
    byId("request-count").textContent = state.pending;
    
    const badge = byId("nav-requests-badge");
    if (badge) badge.textContent = state.pending;

    byId("connection-label").textContent = "C++ Server Connected";
  } catch (err) {
    byId("connection-label").textContent = "Server Offline";
  }
}

async function loadLocations() {
  const data = await api("/api/locations");
  for (const selectId of ["route-from", "route-to", "incident-location"]) {
    const select = byId(selectId);
    if (!select) continue;
    select.replaceChildren();
    data.locations.forEach((location) => {
      const option = document.createElement("option");
      option.value = location.id;
      option.textContent = location.name;
      select.appendChild(option);
    });
  }
  if (data.locations.length > 1 && byId("route-to")) {
    byId("route-to").selectedIndex = 1;
  }
}

function renderRoadsTable(roads) {
  const table = byId("roads-table");
  if (!table) return;
  table.replaceChildren();

  if (!roads || roads.length === 0) {
    const emptyRow = document.createElement("tr");
    emptyRow.innerHTML = `<td colspan="3" class="table-empty">No road connections found matching your search.</td>`;
    table.appendChild(emptyRow);
    return;
  }

  const maxDistance = roads.reduce((max, r) => Math.max(max, r.distance), 1);

  roads.forEach((road) => {
    const row = document.createElement("tr");
    const barWidth = Math.max(15, Math.round((road.distance / maxDistance) * 100));

    row.innerHTML = `
      <td class="td-from">${escapeHtml(road.from)}</td>
      <td class="td-to">${escapeHtml(road.to)}</td>
      <td class="td-dist">
        <div class="dist-bar-wrap">
          <span>${road.distance} km</span>
          <div class="dist-bar" title="${road.distance} km">
            <div class="dist-bar-fill" style="width: ${barWidth}%"></div>
          </div>
        </div>
      </td>
    `;
    table.appendChild(row);
  });
}

async function loadRoads() {
  const data = await api("/api/roads");
  allRoadsData = data.roads || [];
  renderRoadsTable(allRoadsData);
}

// Live Road Filter
const roadSearchInput = byId("road-search");
if (roadSearchInput) {
  roadSearchInput.addEventListener("input", (e) => {
    const query = e.target.value.toLowerCase().trim();
    if (!query) {
      renderRoadsTable(allRoadsData);
      return;
    }
    const filtered = allRoadsData.filter((road) =>
      road.from.toLowerCase().includes(query) ||
      road.to.toLowerCase().includes(query) ||
      `${road.distance} km`.includes(query)
    );
    renderRoadsTable(filtered);
  });
}

// Origin / Destination Swap Button
const swapBtn = byId("swap-route-btn");
if (swapBtn) {
  swapBtn.addEventListener("click", () => {
    const fromSelect = byId("route-from");
    const toSelect = byId("route-to");
    if (!fromSelect || !toSelect) return;
    const tempVal = fromSelect.value;
    fromSelect.value = toSelect.value;
    toSelect.value = tempVal;
  });
}

// Priority Guide Chips Sync
const prioritySelect = byId("incident-priority");
const priorityChips = document.querySelectorAll(".priority-chip");

if (prioritySelect && priorityChips.length > 0) {
  priorityChips.forEach((chip) => {
    chip.addEventListener("click", () => {
      const level = chip.getAttribute("data-level");
      prioritySelect.value = level;
      priorityChips.forEach((c) => c.classList.toggle("active", c === chip));
    });
  });

  prioritySelect.addEventListener("change", (e) => {
    const selectedLevel = e.target.value;
    priorityChips.forEach((chip) => {
      chip.classList.toggle("active", chip.getAttribute("data-level") === selectedLevel);
    });
  });
}

// Route Form Submit Handler
byId("route-form").addEventListener("submit", async (event) => {
  event.preventDefault();
  const result = byId("route-result");
  const submitBtn = byId("route-submit-btn");
  
  result.classList.remove("empty-result");
  result.innerHTML = `
    <div style="display:flex;align-items:center;gap:10px;color:var(--text-secondary);font-size:13px;">
      <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5" style="animation:spin 1s linear infinite;">
        <circle cx="12" cy="12" r="10" stroke-opacity="0.25"></circle>
        <path d="M12 2a10 10 0 0 1 10 10"></path>
      </svg>
      <span>Traversing graph &amp; evaluating shortest routes...</span>
    </div>
  `;

  if (submitBtn) submitBtn.disabled = true;

  try {
    const fromName = byId("route-from").options[byId("route-from").selectedIndex].text;
    const toName = byId("route-to").options[byId("route-to").selectedIndex].text;

    const route = await api("/api/route", {
      method: "POST",
      body: JSON.stringify({
        from: Number(byId("route-from").value),
        to: Number(byId("route-to").value)
      })
    });

    const stopsCount = route.path.length;
    const isStation = (name) => name.toLowerCase().includes("fire station");

    let stepsHtml = "";
    route.path.forEach((place, index) => {
      const isStart = index === 0;
      const isEnd = index === stopsCount - 1;
      let badgeHtml = "";

      if (isStart) {
        badgeHtml = `<span class="node-badge badge-start">Origin</span>`;
      } else if (isEnd) {
        badgeHtml = `<span class="node-badge badge-end">Destination</span>`;
      } else if (isStation(place.name)) {
        badgeHtml = `<span class="node-badge badge-station">Fire Station</span>`;
      }

      stepsHtml += `
        <div class="waypoint-node ${isStart ? 'start' : ''} ${isEnd ? 'end' : ''}">
          <div class="node-bullet">${index + 1}</div>
          <div class="node-info">
            <span class="node-name">${escapeHtml(place.name)}</span>
            ${badgeHtml}
          </div>
          <div class="waypoint-connector"></div>
        </div>
      `;
    });

    result.innerHTML = `
      <div class="route-success-card">
        <div class="route-summary-bar">
          <div class="distance-highlight">
            <span class="label">Total Distance:</span>
            <span class="val">${route.distance}</span>
            <span class="unit">km</span>
          </div>
          <div class="stops-count-badge">
            ${stopsCount} Waypoints &middot; ${stopsCount - 1} Hops
          </div>
        </div>
        <div class="waypoint-steps">
          ${stepsHtml}
        </div>
      </div>
    `;

    logActivity("route", "Route Computed", `${fromName} \u2192 ${toName} (${route.distance} km)`);
  } catch (error) {
    result.innerHTML = `
      <div style="display:flex;align-items:center;gap:10px;color:var(--accent-red);font-size:13px;">
        <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
          <circle cx="12" cy="12" r="10"></circle>
          <line x1="12" y1="8" x2="12" y2="12"></line>
          <line x1="12" y1="16" x2="12.01" y2="16"></line>
        </svg>
        <span>${escapeHtml(error.message)}</span>
      </div>
    `;
  } finally {
    if (submitBtn) submitBtn.disabled = false;
  }
});

// Rescue Request Form Submit Handler
byId("request-form").addEventListener("submit", async (event) => {
  event.preventDefault();
  const message = byId("request-message");
  const submitBtn = byId("request-submit-btn");

  if (submitBtn) submitBtn.disabled = true;

  try {
    const callerVal = byId("caller-name").value.trim();
    const locSelect = byId("incident-location");
    const locName = locSelect.options[locSelect.selectedIndex].text;
    const priorityVal = Number(byId("incident-priority").value);

    const result = await api("/api/requests", {
      method: "POST",
      body: JSON.stringify({
        caller: callerVal,
        location: Number(locSelect.value),
        priority: priorityVal
      })
    });

    showMessage(message, result.message, false);
    byId("caller-name").value = "";
    await refreshSummary();

    logActivity("request", `Incident Logged (Priority ${priorityVal})`, `${callerVal} at ${locName}`);
  } catch (error) {
    showMessage(message, error.message, true);
  } finally {
    if (submitBtn) submitBtn.disabled = false;
  }
});

// Dispatch Button Click Handler
byId("dispatch-button").addEventListener("click", async () => {
  const result = byId("dispatch-result");
  const dispatchBtn = byId("dispatch-button");

  result.innerHTML = `
    <div style="display:flex;align-items:center;gap:8px;color:var(--text-secondary);">
      <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5" style="animation:spin 1s linear infinite;">
        <circle cx="12" cy="12" r="10" stroke-opacity="0.25"></circle>
        <path d="M12 2a10 10 0 0 1 10 10"></path>
      </svg>
      <span>Searching nearest fire station and popping Max-Heap...</span>
    </div>
  `;

  if (dispatchBtn) dispatchBtn.disabled = true;

  try {
    const dispatch = await api("/api/dispatch", { method: "POST", body: "{}" });
    
    const priorityLabels = {
      1: "Level 1 &middot; Low",
      2: "Level 2 &middot; Normal",
      3: "Level 3 &middot; Urgent",
      4: "Level 4 &middot; High",
      5: "Level 5 &middot; Critical"
    };
    const pLabel = priorityLabels[dispatch.priority] || `Priority ${dispatch.priority}`;

    const pathStepsHtml = dispatch.path.map((place, idx) => {
      const isLast = idx === dispatch.path.length - 1;
      return `<span class="path-step">${escapeHtml(place.name)}</span>${!isLast ? '<span class="path-arrow">&rarr;</span>' : ''}`;
    }).join(" ");

    result.innerHTML = `
      <div class="dispatch-card">
        <div class="dispatch-meta-row">
          <div class="dispatch-caller-wrap">
            <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M20 21v-2a4 4 0 0 0-4-4H8a4 4 0 0 0-4 4v2"></path>
              <circle cx="12" cy="7" r="4"></circle>
            </svg>
            <strong>${escapeHtml(dispatch.caller)}</strong>
          </div>
          <span class="priority-badge p${dispatch.priority}">${pLabel}</span>
        </div>

        <div class="dispatch-station-row">
          <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
            <path d="M12 22s8-4 8-10V5l-8-3-8 3v7c0 6 8 10 8 10z"/>
          </svg>
          <span>Unit Deployed from: <strong>${escapeHtml(dispatch.station)}</strong> &bull; Transit Distance: <strong>${dispatch.distance} km</strong></span>
        </div>

        <div class="dispatch-path-inline">
          ${pathStepsHtml}
        </div>
      </div>
    `;

    await refreshSummary();
    logActivity("dispatch", `Unit Dispatched (P${dispatch.priority})`, `From ${dispatch.station} to ${dispatch.caller} (${dispatch.distance} km)`);
  } catch (error) {
    result.innerHTML = `
      <div style="color:var(--accent-red);font-weight:600;display:flex;align-items:center;gap:8px;">
        <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
          <circle cx="12" cy="12" r="10"></circle>
          <line x1="12" y1="8" x2="12" y2="12"></line>
          <line x1="12" y1="16" x2="12.01" y2="16"></line>
        </svg>
        <span>${escapeHtml(error.message)}</span>
      </div>
    `;
  } finally {
    if (dispatchBtn) dispatchBtn.disabled = false;
  }
});

// Keyframe Spin Injection
const spinStyle = document.createElement("style");
spinStyle.textContent = `@keyframes spin { to { transform: rotate(360deg); } }`;
document.head.appendChild(spinStyle);

// Initialize Tab from URL Hash
const initialHash = window.location.hash.replace("#", "");
if (initialHash && tabTitles[initialHash]) {
  switchTab(initialHash);
}

// Initial Data Loading
Promise.all([loadLocations(), loadRoads(), refreshSummary()]).catch((error) => {
  const connLabel = byId("connection-label");
  if (connLabel) {
    connLabel.textContent = error.message;
    connLabel.style.color = "#ff7d82";
  }
});
)JS";
