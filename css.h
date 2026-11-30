#pragma once

#include <string>

inline const std::string css_content = R"CSS(
@import url('https://fonts.googleapis.com/css2?family=Plus+Jakarta+Sans:wght@400;500;600;700;800&family=JetBrains+Mono:wght@500;600;700&display=swap');

:root {
  color-scheme: dark;
  
  /* Color Palette - Enterprise Dark Navy & Teal Accents */
  --bg-app: #080d1a;
  --bg-sidebar: #0b1222;
  --bg-sidebar-hover: rgba(255, 255, 255, 0.05);
  --bg-sidebar-active: rgba(59, 130, 246, 0.14);
  --bg-header: rgba(11, 18, 34, 0.85);
  --bg-card: rgba(14, 23, 42, 0.75);
  --bg-card-solid: #0e172a;
  --bg-card-hover: rgba(20, 32, 58, 0.85);
  --bg-input: #09101d;
  
  --line-subtle: rgba(255, 255, 255, 0.07);
  --line-medium: rgba(255, 255, 255, 0.12);
  --line-strong: rgba(255, 255, 255, 0.2);
  
  --text-primary: #f8fafc;
  --text-secondary: #94a3b8;
  --text-muted: #64748b;
  
  --accent-blue: #3b82f6;
  --accent-blue-light: #60a5fa;
  --accent-teal: #14b8a6;
  --accent-teal-light: #2dd4bf;
  --accent-cyan: #06b6d4;
  --accent-cyan-light: #22d3ee;
  --accent-emerald: #10b981;
  --accent-amber: #f59e0b;
  --accent-orange: #f97316;
  --accent-red: #ef4444;
  --accent-red-light: #f87171;
  --accent-purple: #8b5cf6;
  
  --sidebar-width: 270px;
  --header-height: 72px;
  
  --radius-sm: 8px;
  --radius-md: 12px;
  --radius-lg: 16px;
  --radius-xl: 20px;
  
  --shadow-sm: 0 2px 8px rgba(0, 0, 0, 0.35);
  --shadow-md: 0 8px 24px -4px rgba(0, 0, 0, 0.45);
  --shadow-lg: 0 16px 40px -8px rgba(0, 0, 0, 0.6);
  --shadow-glow-teal: 0 0 24px -4px rgba(20, 184, 166, 0.3);
  --shadow-glow-blue: 0 0 24px -4px rgba(59, 130, 246, 0.3);
  
  --font-sans: 'Plus Jakarta Sans', system-ui, -apple-system, 'Segoe UI', Roboto, sans-serif;
  --font-mono: 'JetBrains Mono', ui-monospace, SFMono-Regular, Menlo, monospace;
}

*, *::before, *::after {
  box-sizing: border-box;
  margin: 0;
  padding: 0;
}

body {
  font-family: var(--font-sans);
  background-color: var(--bg-app);
  color: var(--text-primary);
  min-height: 100vh;
  line-height: 1.5;
  -webkit-font-smoothing: antialiased;
  overflow-x: hidden;
}

/* Background Subtle Grid Effect */
body::before {
  content: "";
  position: fixed;
  inset: 0;
  background-image: 
    linear-gradient(rgba(255, 255, 255, 0.015) 1px, transparent 1px),
    linear-gradient(90deg, rgba(255, 255, 255, 0.015) 1px, transparent 1px);
  background-size: 36px 36px;
  pointer-events: none;
  z-index: -1;
}

/* Background Ambient Lighting */
body::after {
  content: "";
  position: fixed;
  top: 0;
  right: 0;
  width: 600px;
  height: 600px;
  background: radial-gradient(circle at 100% 0%, rgba(20, 184, 166, 0.07) 0%, transparent 60%);
  pointer-events: none;
  z-index: -1;
}

/* ==========================================================================
   APP CONTAINER & LAYOUT (SIDEBAR + MAIN CONTENT)
   ========================================================================== */
.app-layout {
  display: flex;
  min-height: 100vh;
}

/* Sidebar Styles */
.app-sidebar {
  width: var(--sidebar-width);
  background: var(--bg-sidebar);
  border-right: 1px solid var(--line-subtle);
  display: flex;
  flex-direction: column;
  position: fixed;
  top: 0;
  bottom: 0;
  left: 0;
  z-index: 100;
  transition: transform 0.3s cubic-bezier(0.16, 1, 0.3, 1);
}

.sidebar-header {
  height: var(--header-height);
  padding: 0 20px;
  display: flex;
  align-items: center;
  gap: 12px;
  border-bottom: 1px solid var(--line-subtle);
}

.brand-badge {
  width: 40px;
  height: 40px;
  border-radius: var(--radius-md);
  background: linear-gradient(135deg, #0ea5e9 0%, #14b8a6 50%, #10b981 100%);
  color: #fff;
  display: grid;
  place-items: center;
  box-shadow: 0 4px 14px rgba(20, 184, 166, 0.35);
  flex-shrink: 0;
}

.brand-badge svg {
  width: 20px;
  height: 20px;
}

.brand-info strong {
  display: block;
  font-size: 14px;
  font-weight: 800;
  letter-spacing: -0.01em;
  color: #fff;
}

.brand-info small {
  display: block;
  font-size: 10px;
  font-weight: 700;
  color: var(--accent-teal-light);
  letter-spacing: 0.1em;
  text-transform: uppercase;
}

/* Sidebar Navigation */
.sidebar-nav {
  flex: 1;
  padding: 24px 14px;
  display: flex;
  flex-direction: column;
  gap: 6px;
  overflow-y: auto;
}

.nav-section-title {
  font-size: 10px;
  font-weight: 800;
  text-transform: uppercase;
  letter-spacing: 0.12em;
  color: var(--text-muted);
  padding: 8px 12px 4px;
}

.nav-item {
  display: flex;
  align-items: center;
  gap: 12px;
  padding: 11px 14px;
  border-radius: var(--radius-md);
  color: var(--text-secondary);
  font-size: 13px;
  font-weight: 600;
  text-decoration: none;
  cursor: pointer;
  transition: all 0.2s ease;
  position: relative;
  border: 1px solid transparent;
}

.nav-item:hover {
  background: var(--bg-sidebar-hover);
  color: #fff;
}

.nav-item.active {
  background: var(--bg-sidebar-active);
  color: #fff;
  border-color: rgba(59, 130, 246, 0.35);
  box-shadow: 0 2px 10px rgba(59, 130, 246, 0.15);
}

.nav-item.active::before {
  content: "";
  position: absolute;
  left: 0;
  top: 8px;
  bottom: 8px;
  width: 3px;
  border-radius: 0 3px 3px 0;
  background: var(--accent-blue);
}

.nav-icon {
  display: grid;
  place-items: center;
  color: currentColor;
  flex-shrink: 0;
}

.nav-icon svg {
  width: 18px;
  height: 18px;
}

.nav-label {
  flex: 1;
}

.nav-badge {
  font-family: var(--font-mono);
  font-size: 10px;
  font-weight: 700;
  padding: 2px 7px;
  border-radius: 9999px;
  background: rgba(245, 158, 11, 0.2);
  color: #fbbf24;
  border: 1px solid rgba(245, 158, 11, 0.35);
}

/* Sidebar Footer */
.sidebar-footer {
  padding: 16px 18px;
  border-top: 1px solid var(--line-subtle);
  background: rgba(0, 0, 0, 0.2);
  display: flex;
  flex-direction: column;
  gap: 12px;
}

.system-status-pill {
  display: flex;
  align-items: center;
  gap: 9px;
  padding: 8px 12px;
  border-radius: var(--radius-sm);
  background: rgba(16, 185, 129, 0.08);
  border: 1px solid rgba(16, 185, 129, 0.25);
  color: #6ee7b7;
  font-size: 11.5px;
  font-weight: 600;
}

.status-dot {
  position: relative;
  width: 7px;
  height: 7px;
  border-radius: 50%;
  background: #10b981;
  flex-shrink: 0;
}

.status-dot::after {
  content: "";
  position: absolute;
  inset: -3px;
  border-radius: 50%;
  background: rgba(16, 185, 129, 0.45);
  animation: pulse-ring 2s cubic-bezier(0.215, 0.61, 0.355, 1) infinite;
}

@keyframes pulse-ring {
  0% { transform: scale(0.6); opacity: 1; }
  50% { transform: scale(1.6); opacity: 0; }
  100% { transform: scale(1.6); opacity: 0; }
}

.sidebar-meta-row {
  display: flex;
  align-items: center;
  justify-content: space-between;
  color: var(--text-muted);
  font-size: 11px;
}

.sidebar-meta-row span.mono {
  font-family: var(--font-mono);
  color: var(--text-secondary);
}

/* ==========================================================================
   MAIN CONTENT WRAPPER
   ========================================================================== */
.app-main {
  flex: 1;
  margin-left: var(--sidebar-width);
  display: flex;
  flex-direction: column;
  min-width: 0;
}

/* Top Header Bar */
.app-header {
  height: var(--header-height);
  padding: 0 32px;
  display: flex;
  align-items: center;
  justify-content: space-between;
  border-bottom: 1px solid var(--line-subtle);
  background: var(--bg-header);
  backdrop-filter: blur(16px);
  position: sticky;
  top: 0;
  z-index: 90;
}

.header-left {
  display: flex;
  align-items: center;
  gap: 16px;
}

.mobile-toggle {
  display: none;
  background: transparent;
  border: 1px solid var(--line-subtle);
  color: var(--text-secondary);
  border-radius: var(--radius-sm);
  width: 36px;
  height: 36px;
  place-items: center;
  cursor: pointer;
}

.header-title-wrap h1 {
  font-size: 18px;
  font-weight: 700;
  color: #fff;
  letter-spacing: -0.01em;
}

.header-breadcrumb {
  font-size: 11px;
  color: var(--text-muted);
  display: flex;
  align-items: center;
  gap: 6px;
}

.header-breadcrumb span.active-crumb {
  color: var(--accent-cyan-light);
  font-weight: 600;
}

.header-right {
  display: flex;
  align-items: center;
  gap: 16px;
}

.clock-pill {
  font-family: var(--font-mono);
  font-size: 12px;
  font-weight: 600;
  padding: 6px 14px;
  border-radius: 9999px;
  background: rgba(255, 255, 255, 0.04);
  border: 1px solid var(--line-subtle);
  color: var(--text-secondary);
  display: flex;
  align-items: center;
  gap: 8px;
}

.clock-pill svg {
  width: 14px;
  height: 14px;
  color: var(--accent-teal);
}

.demo-tag {
  font-size: 10.5px;
  font-weight: 700;
  letter-spacing: 0.08em;
  text-transform: uppercase;
  padding: 4px 10px;
  border-radius: var(--radius-sm);
  background: rgba(139, 92, 246, 0.12);
  color: #c084fc;
  border: 1px solid rgba(139, 92, 246, 0.25);
}

/* ==========================================================================
   TAB PANES & VIEWS
   ========================================================================== */
.content-body {
  padding: 32px;
  flex: 1;
}

.tab-pane {
  display: none;
  animation: tabFadeIn 0.22s ease-out forwards;
}

.tab-pane.active {
  display: block;
}

@keyframes tabFadeIn {
  from {
    opacity: 0;
    transform: translateY(4px);
  }
  to {
    opacity: 1;
    transform: translateY(0);
  }
}

/* Page Intro Banner */
.page-intro {
  margin-bottom: 24px;
}

.page-intro-header {
  display: flex;
  align-items: flex-start;
  justify-content: space-between;
  gap: 20px;
  flex-wrap: wrap;
}

.page-intro h2 {
  font-size: 24px;
  font-weight: 800;
  color: #fff;
  letter-spacing: -0.02em;
}

.page-intro p {
  color: var(--text-secondary);
  font-size: 14px;
  margin-top: 4px;
  max-width: 760px;
  line-height: 1.6;
}

/* ==========================================================================
   METRICS / KPI STAT CARDS
   ========================================================================== */
.stats {
  display: grid;
  grid-template-columns: repeat(4, 1fr);
  gap: 16px;
  margin-bottom: 28px;
}

.stat-card {
  position: relative;
  padding: 20px;
  background: var(--bg-card);
  border: 1px solid var(--line-subtle);
  border-radius: var(--radius-lg);
  backdrop-filter: blur(12px);
  transition: all 0.25s ease;
  overflow: hidden;
}

.stat-card:hover {
  transform: translateY(-2px);
  border-color: var(--line-medium);
  box-shadow: var(--shadow-md);
}

.stat-card::before {
  content: "";
  position: absolute;
  top: 0;
  left: 0;
  right: 0;
  height: 2px;
  background: linear-gradient(90deg, transparent, rgba(255, 255, 255, 0.2), transparent);
}

.stat-header {
  display: flex;
  align-items: center;
  justify-content: space-between;
  margin-bottom: 12px;
}

.stat-label {
  font-size: 11px;
  font-weight: 700;
  text-transform: uppercase;
  letter-spacing: 0.12em;
  color: var(--text-secondary);
}

.stat-icon {
  display: grid;
  place-items: center;
  width: 34px;
  height: 34px;
  border-radius: var(--radius-sm);
  background: rgba(255, 255, 255, 0.04);
  color: var(--text-secondary);
}

.stat-icon svg {
  width: 18px;
  height: 18px;
}

.stat-value {
  font-family: var(--font-mono);
  font-size: 32px;
  font-weight: 800;
  letter-spacing: -0.04em;
  line-height: 1;
  color: #fff;
  display: block;
}

.stat-caption {
  margin-top: 8px;
  color: var(--text-muted);
  font-size: 12px;
  display: block;
}

.stat-card.accent-locations { border-left: 3px solid var(--accent-blue); }
.stat-card.accent-locations .stat-icon { background: rgba(59, 130, 246, 0.12); color: var(--accent-blue-light); }

.stat-card.accent-roads { border-left: 3px solid var(--accent-purple); }
.stat-card.accent-roads .stat-icon { background: rgba(139, 92, 246, 0.12); color: #c084fc; }

.stat-card.accent-requests {
  border-left: 3px solid var(--accent-amber);
  background: linear-gradient(145deg, rgba(30, 22, 14, 0.5), rgba(14, 23, 42, 0.8));
}
.stat-card.accent-requests .stat-icon { background: rgba(245, 158, 11, 0.15); color: #fbbf24; }
.stat-card.accent-requests .stat-value { color: #fde68a; }

.stat-card.accent-stations { border-left: 3px solid var(--accent-teal); }
.stat-card.accent-stations .stat-icon { background: rgba(20, 184, 166, 0.12); color: var(--accent-teal-light); }

/* ==========================================================================
   PANEL AND CARD STYLING
   ========================================================================== */
.card-grid-2 {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 24px;
  margin-bottom: 28px;
}

.panel {
  background: var(--bg-card);
  border: 1px solid var(--line-subtle);
  border-radius: var(--radius-xl);
  padding: 26px;
  backdrop-filter: blur(14px);
  position: relative;
  overflow: hidden;
  transition: border-color 0.25s ease;
}

.panel:hover {
  border-color: var(--line-medium);
}

.panel-header {
  display: flex;
  align-items: flex-start;
  gap: 14px;
  margin-bottom: 12px;
}

.panel-icon-wrap {
  width: 44px;
  height: 44px;
  border-radius: var(--radius-md);
  display: grid;
  place-items: center;
  flex-shrink: 0;
}

.panel-icon-wrap svg {
  width: 22px;
  height: 22px;
}

.route-icon-wrap { background: rgba(59, 130, 246, 0.12); color: var(--accent-blue-light); border: 1px solid rgba(59, 130, 246, 0.25); }
.request-icon-wrap { background: rgba(239, 68, 68, 0.12); color: var(--accent-red-light); border: 1px solid rgba(239, 68, 68, 0.25); }
.dispatch-icon-wrap { background: rgba(20, 184, 166, 0.12); color: var(--accent-teal-light); border: 1px solid rgba(20, 184, 166, 0.25); }
.topology-icon-wrap { background: rgba(139, 92, 246, 0.12); color: #c084fc; border: 1px solid rgba(139, 92, 246, 0.25); }
.tech-icon-wrap { background: rgba(6, 182, 212, 0.12); color: var(--accent-cyan-light); border: 1px solid rgba(6, 182, 212, 0.25); }

.panel-title-group h2, .panel-title-group h3 {
  font-size: 18px;
  font-weight: 700;
  letter-spacing: -0.01em;
  color: #fff;
}

.panel-title-group .eyebrow {
  font-size: 10px;
  font-weight: 800;
  letter-spacing: 0.12em;
  text-transform: uppercase;
  color: var(--text-muted);
  margin-bottom: 2px;
}

.panel-desc {
  color: var(--text-secondary);
  font-size: 13px;
  line-height: 1.6;
  margin-bottom: 20px;
}

/* ==========================================================================
   FORM CONTROLS & INPUTS
   ========================================================================== */
.form-stack {
  display: flex;
  flex-direction: column;
  gap: 16px;
}

.form-group {
  display: flex;
  flex-direction: column;
  gap: 7px;
  position: relative;
}

.form-group label {
  font-size: 12px;
  font-weight: 600;
  color: #cbd5e1;
  display: flex;
  align-items: center;
  justify-content: space-between;
}

.form-group label span.label-hint {
  font-size: 11px;
  font-weight: 500;
  color: var(--text-muted);
}

.input-with-icon {
  position: relative;
  display: flex;
  align-items: center;
}

.input-icon {
  position: absolute;
  left: 14px;
  color: var(--text-muted);
  display: grid;
  place-items: center;
  pointer-events: none;
}

.input-icon svg {
  width: 16px;
  height: 16px;
}

.select-wrap {
  position: relative;
  width: 100%;
}

.select-wrap::after {
  content: "";
  position: absolute;
  right: 14px;
  top: 50%;
  transform: translateY(-50%);
  width: 0;
  height: 0;
  border-left: 5px solid transparent;
  border-right: 5px solid transparent;
  border-top: 5px solid var(--text-muted);
  pointer-events: none;
}

select, input[type="text"] {
  width: 100%;
  height: 44px;
  background-color: var(--bg-input);
  border: 1px solid rgba(255, 255, 255, 0.12);
  border-radius: var(--radius-md);
  color: var(--text-primary);
  padding: 0 14px;
  font-family: inherit;
  font-size: 13px;
  font-weight: 500;
  transition: all 0.2s ease;
  outline: none;
  appearance: none;
}

.input-with-icon input[type="text"] {
  padding-left: 40px;
}

select {
  padding-right: 36px;
  cursor: pointer;
}

select:focus, input[type="text"]:focus {
  border-color: var(--accent-blue);
  box-shadow: 0 0 0 3px rgba(59, 130, 246, 0.2);
  background-color: #0c1424;
}

/* Swap button between origin and destination */
.route-swap-row {
  display: flex;
  align-items: center;
  justify-content: center;
  margin: -6px 0;
  position: relative;
  z-index: 2;
}

.swap-btn {
  background: rgba(255, 255, 255, 0.05);
  border: 1px solid var(--line-medium);
  border-radius: 9999px;
  width: 32px;
  height: 32px;
  display: grid;
  place-items: center;
  color: var(--text-secondary);
  cursor: pointer;
  transition: all 0.2s ease;
}

.swap-btn:hover {
  background: rgba(59, 130, 246, 0.2);
  color: #fff;
  border-color: var(--accent-blue);
  transform: rotate(180deg);
}

.swap-btn svg {
  width: 14px;
  height: 14px;
}

/* Priority Guide Chips */
.priority-guide {
  display: grid;
  grid-template-columns: repeat(5, 1fr);
  gap: 6px;
  margin-top: 4px;
}

.priority-chip {
  text-align: center;
  font-size: 10px;
  font-weight: 700;
  padding: 5px 2px;
  border-radius: 6px;
  background: rgba(255, 255, 255, 0.04);
  color: var(--text-muted);
  border: 1px solid transparent;
  cursor: pointer;
  transition: all 0.15s ease;
}

.priority-chip:hover, .priority-chip.active {
  border-color: currentColor;
}

.priority-chip[data-level="1"] { color: #94a3b8; }
.priority-chip[data-level="2"] { color: #60a5fa; }
.priority-chip[data-level="3"] { color: #f59e0b; }
.priority-chip[data-level="4"] { color: #fb923c; }
.priority-chip[data-level="5"] { color: #f87171; }

.priority-chip.active[data-level="1"] { background: rgba(148, 163, 184, 0.15); }
.priority-chip.active[data-level="2"] { background: rgba(96, 165, 250, 0.15); }
.priority-chip.active[data-level="3"] { background: rgba(245, 158, 11, 0.15); }
.priority-chip.active[data-level="4"] { background: rgba(251, 146, 60, 0.15); }
.priority-chip.active[data-level="5"] { background: rgba(248, 113, 113, 0.2); }

/* Buttons */
.btn {
  height: 46px;
  border-radius: var(--radius-md);
  padding: 0 20px;
  display: inline-flex;
  align-items: center;
  justify-content: center;
  gap: 10px;
  font-family: inherit;
  font-size: 13px;
  font-weight: 700;
  letter-spacing: 0.01em;
  cursor: pointer;
  border: none;
  transition: all 0.2s cubic-bezier(0.16, 1, 0.3, 1);
  text-decoration: none;
}

.btn:hover {
  transform: translateY(-1px);
}

.btn:active {
  transform: translateY(0);
}

.btn:disabled {
  opacity: 0.6;
  cursor: not-allowed;
  transform: none !important;
}

.btn-primary {
  background: linear-gradient(135deg, #2563eb 0%, #3b82f6 50%, #60a5fa 100%);
  color: #fff;
  box-shadow: 0 4px 14px rgba(37, 99, 235, 0.3);
}

.btn-primary:hover {
  box-shadow: 0 6px 20px rgba(37, 99, 235, 0.45);
  filter: brightness(1.05);
}

.btn-secondary {
  background: linear-gradient(135deg, #dc2626 0%, #ef4444 50%, #f87171 100%);
  color: #fff;
  box-shadow: 0 4px 14px rgba(220, 38, 38, 0.3);
}

.btn-secondary:hover {
  box-shadow: 0 6px 20px rgba(220, 38, 38, 0.45);
  filter: brightness(1.05);
}

.btn-dispatch {
  background: linear-gradient(135deg, #0d9488 0%, #14b8a6 50%, #2dd4bf 100%);
  color: #04241e;
  font-weight: 800;
  box-shadow: 0 4px 16px rgba(20, 184, 166, 0.35);
  font-size: 14px;
}

.btn-dispatch:hover {
  box-shadow: 0 6px 24px rgba(20, 184, 166, 0.5);
  filter: brightness(1.06);
}

.btn-outline {
  background: rgba(255, 255, 255, 0.05);
  border: 1px solid var(--line-medium);
  color: var(--text-primary);
}

.btn-outline:hover {
  background: rgba(255, 255, 255, 0.1);
  border-color: var(--line-strong);
}

.btn-icon {
  display: grid;
  place-items: center;
  transition: transform 0.2s ease;
}

.btn:hover .btn-icon {
  transform: translateX(2px);
}

/* ==========================================================================
   ROUTE RESULT & WAYPOINT VISUALIZER
   ========================================================================== */
.result-box {
  margin-top: 18px;
  border-radius: var(--radius-lg);
  padding: 20px;
  background: rgba(9, 16, 29, 0.85);
  border: 1px solid var(--line-subtle);
  min-height: 90px;
  transition: all 0.25s ease;
}

.empty-result {
  display: flex;
  align-items: center;
  gap: 12px;
  color: var(--text-muted);
  font-size: 13px;
  font-style: italic;
  padding: 32px 18px;
  justify-content: center;
}

.empty-result svg {
  width: 20px;
  height: 20px;
  opacity: 0.6;
}

.route-success-card {
  display: flex;
  flex-direction: column;
  gap: 18px;
}

.route-summary-bar {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding-bottom: 14px;
  border-bottom: 1px solid var(--line-subtle);
  flex-wrap: wrap;
  gap: 12px;
}

.distance-highlight {
  display: flex;
  align-items: baseline;
  gap: 6px;
}

.distance-highlight span.label {
  font-size: 11px;
  font-weight: 700;
  text-transform: uppercase;
  letter-spacing: 0.1em;
  color: var(--text-secondary);
}

.distance-highlight span.val {
  font-family: var(--font-mono);
  font-size: 26px;
  font-weight: 800;
  color: var(--accent-cyan-light);
}

.distance-highlight span.unit {
  font-size: 14px;
  font-weight: 700;
  color: var(--accent-cyan);
}

.stops-count-badge {
  font-size: 11px;
  font-weight: 700;
  padding: 5px 12px;
  border-radius: 9999px;
  background: rgba(59, 130, 246, 0.12);
  color: var(--accent-blue-light);
  border: 1px solid rgba(59, 130, 246, 0.25);
}

/* Stepped Path Visualizer */
.waypoint-steps {
  display: flex;
  flex-direction: column;
  gap: 10px;
}

.waypoint-node {
  display: flex;
  align-items: center;
  gap: 14px;
  position: relative;
}

.node-bullet {
  width: 30px;
  height: 30px;
  border-radius: 50%;
  background: rgba(255, 255, 255, 0.08);
  border: 2px solid var(--text-muted);
  display: grid;
  place-items: center;
  font-size: 11px;
  font-weight: 800;
  font-family: var(--font-mono);
  color: #fff;
  flex-shrink: 0;
  z-index: 2;
}

.waypoint-node.start .node-bullet {
  background: #10b981;
  border-color: #34d399;
  box-shadow: 0 0 12px rgba(16, 185, 129, 0.45);
}

.waypoint-node.end .node-bullet {
  background: #ef4444;
  border-color: #f87171;
  box-shadow: 0 0 12px rgba(239, 68, 68, 0.45);
}

.node-info {
  display: flex;
  align-items: center;
  gap: 10px;
  flex: 1;
}

.node-name {
  font-size: 13.5px;
  font-weight: 600;
  color: var(--text-primary);
}

.node-badge {
  font-size: 9px;
  font-weight: 800;
  padding: 2px 7px;
  border-radius: 4px;
  text-transform: uppercase;
  letter-spacing: 0.05em;
}

.node-badge.badge-start { background: rgba(16, 185, 129, 0.15); color: #34d399; border: 1px solid rgba(16, 185, 129, 0.3); }
.node-badge.badge-end { background: rgba(239, 68, 68, 0.15); color: #f87171; border: 1px solid rgba(239, 68, 68, 0.3); }
.node-badge.badge-station { background: rgba(245, 158, 11, 0.15); color: #fbbf24; border: 1px solid rgba(245, 158, 11, 0.3); }

.waypoint-connector {
  position: absolute;
  left: 14px;
  top: 28px;
  width: 2px;
  height: calc(100% + 10px);
  background: linear-gradient(to bottom, rgba(59, 130, 246, 0.5), rgba(20, 184, 166, 0.5));
  z-index: 1;
}

.waypoint-node:last-child .waypoint-connector {
  display: none;
}

/* Toast Messages */
.message {
  min-height: 24px;
  padding: 10px 14px;
  border-radius: var(--radius-sm);
  font-size: 12px;
  font-weight: 600;
  display: none;
  align-items: center;
  gap: 8px;
}

.message.show {
  display: flex;
  animation: fadeIn 0.25s ease;
}

.message:not(.error) {
  background: rgba(16, 185, 129, 0.12);
  border: 1px solid rgba(16, 185, 129, 0.3);
  color: #34d399;
}

.message.error {
  background: rgba(239, 68, 68, 0.12);
  border: 1px solid rgba(239, 68, 68, 0.3);
  color: #f87171;
}

@keyframes fadeIn {
  from { opacity: 0; transform: translateY(-4px); }
  to { opacity: 1; transform: translateY(0); }
}

/* ==========================================================================
   DISPATCH CENTER STYLING
   ========================================================================== */
.stations-overview {
  display: grid;
  grid-template-columns: repeat(3, 1fr);
  gap: 16px;
  margin-bottom: 24px;
}

.station-status-card {
  background: rgba(11, 19, 36, 0.6);
  border: 1px solid var(--line-subtle);
  border-radius: var(--radius-lg);
  padding: 18px;
  display: flex;
  align-items: center;
  gap: 14px;
}

.station-badge-icon {
  width: 40px;
  height: 40px;
  border-radius: var(--radius-md);
  background: rgba(20, 184, 166, 0.15);
  color: var(--accent-teal-light);
  display: grid;
  place-items: center;
  flex-shrink: 0;
}

.station-badge-icon svg {
  width: 20px;
  height: 20px;
}

.station-info strong {
  display: block;
  font-size: 13.5px;
  font-weight: 700;
  color: #fff;
}

.station-info span {
  display: block;
  font-size: 11px;
  color: var(--text-muted);
}

.dispatch-action-card {
  background: linear-gradient(135deg, rgba(14, 25, 48, 0.95), rgba(9, 28, 36, 0.95));
  border: 1px solid rgba(20, 184, 166, 0.3);
  border-radius: var(--radius-xl);
  padding: 28px;
  margin-bottom: 24px;
  box-shadow: var(--shadow-glow-teal);
  position: relative;
  overflow: hidden;
}

.dispatch-action-card::before {
  content: "";
  position: absolute;
  top: 0;
  left: 0;
  width: 4px;
  height: 100%;
  background: linear-gradient(to bottom, var(--accent-teal), var(--accent-cyan));
}

.dispatch-result {
  border-radius: var(--radius-lg);
  padding: 20px;
  border: 1px solid rgba(20, 184, 166, 0.25);
  background: rgba(4, 16, 20, 0.7);
  font-size: 13px;
  min-height: 60px;
  display: flex;
  flex-direction: column;
  justify-content: center;
  color: #a7f3d0;
  margin-top: 18px;
}

.dispatch-card {
  display: flex;
  flex-direction: column;
  gap: 14px;
}

.dispatch-meta-row {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  padding-bottom: 12px;
  border-bottom: 1px solid rgba(20, 184, 166, 0.2);
}

.dispatch-caller-wrap {
  display: flex;
  align-items: center;
  gap: 8px;
}

.dispatch-caller-wrap strong {
  color: #fff;
  font-size: 16px;
}

.priority-badge {
  font-family: var(--font-mono);
  font-size: 10.5px;
  font-weight: 800;
  padding: 4px 10px;
  border-radius: 9999px;
  text-transform: uppercase;
  letter-spacing: 0.05em;
  display: inline-flex;
  align-items: center;
  gap: 6px;
}

.priority-badge.p5 { background: rgba(239, 68, 68, 0.2); color: #fca5a5; border: 1px solid rgba(239, 68, 68, 0.4); }
.priority-badge.p4 { background: rgba(249, 115, 22, 0.2); color: #fdba74; border: 1px solid rgba(249, 115, 22, 0.4); }
.priority-badge.p3 { background: rgba(245, 158, 11, 0.2); color: #fde047; border: 1px solid rgba(245, 158, 11, 0.4); }
.priority-badge.p2 { background: rgba(59, 130, 246, 0.2); color: #93c5fd; border: 1px solid rgba(59, 130, 246, 0.4); }
.priority-badge.p1 { background: rgba(148, 163, 184, 0.2); color: #cbd5e1; border: 1px solid rgba(148, 163, 184, 0.4); }

.dispatch-station-row {
  display: flex;
  align-items: center;
  gap: 8px;
  color: #cbd5e1;
  font-size: 13px;
}

.dispatch-station-row strong {
  color: var(--accent-cyan-light);
}

.dispatch-path-inline {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  gap: 6px;
  font-size: 12.5px;
  color: #94a3b8;
  background: rgba(0, 0, 0, 0.35);
  padding: 12px 14px;
  border-radius: var(--radius-sm);
}

.dispatch-path-inline span.path-step {
  color: #e2e8f0;
  font-weight: 600;
}

.dispatch-path-inline span.path-arrow {
  color: var(--accent-cyan);
  font-size: 12px;
}

/* ==========================================================================
   NETWORK TOPOLOGY & ROADS TABLE
   ========================================================================== */
.roads-header-wrap {
  display: flex;
  align-items: center;
  justify-content: space-between;
  margin-bottom: 20px;
  gap: 16px;
  flex-wrap: wrap;
}

.search-box {
  position: relative;
  display: flex;
  align-items: center;
}

.search-box svg {
  position: absolute;
  left: 12px;
  width: 15px;
  height: 15px;
  color: var(--text-muted);
  pointer-events: none;
}

.search-box input {
  height: 40px;
  width: 260px;
  padding-left: 38px;
  padding-right: 14px;
  font-size: 12.5px;
  background: rgba(9, 16, 29, 0.7);
  border: 1px solid var(--line-subtle);
  border-radius: var(--radius-sm);
  transition: all 0.25s ease;
}

.search-box input:focus {
  width: 320px;
  border-color: var(--accent-purple);
  box-shadow: 0 0 0 3px rgba(139, 92, 246, 0.2);
}

.table-wrap {
  max-height: 460px;
  overflow-y: auto;
  border: 1px solid var(--line-subtle);
  border-radius: var(--radius-md);
  background: rgba(9, 16, 29, 0.6);
}

.table-wrap::-webkit-scrollbar { width: 6px; }
.table-wrap::-webkit-scrollbar-track { background: rgba(0, 0, 0, 0.2); }
.table-wrap::-webkit-scrollbar-thumb { background: rgba(255, 255, 255, 0.15); border-radius: 9999px; }
.table-wrap::-webkit-scrollbar-thumb:hover { background: rgba(255, 255, 255, 0.25); }

table {
  width: 100%;
  border-collapse: collapse;
  text-align: left;
  font-size: 13px;
}

thead {
  position: sticky;
  top: 0;
  background: #0f192c;
  z-index: 10;
  border-bottom: 1px solid var(--line-medium);
}

th {
  padding: 13px 18px;
  font-size: 11px;
  font-weight: 700;
  letter-spacing: 0.1em;
  text-transform: uppercase;
  color: var(--text-secondary);
}

td {
  padding: 13px 18px;
  border-bottom: 1px solid rgba(255, 255, 255, 0.04);
  color: var(--text-primary);
  transition: background 0.15s ease;
}

tbody tr:hover td {
  background: rgba(59, 130, 246, 0.07);
}

tbody tr:last-child td {
  border-bottom: none;
}

td.td-from, td.td-to {
  font-weight: 500;
}

td.td-dist {
  font-family: var(--font-mono);
  font-weight: 700;
  color: var(--accent-cyan);
  white-space: nowrap;
}

.dist-bar-wrap {
  display: inline-flex;
  align-items: center;
  gap: 10px;
}

.dist-bar {
  width: 50px;
  height: 5px;
  background: rgba(255, 255, 255, 0.1);
  border-radius: 3px;
  overflow: hidden;
}

.dist-bar-fill {
  height: 100%;
  background: linear-gradient(90deg, var(--accent-cyan), var(--accent-blue));
  border-radius: 3px;
}

.table-empty {
  text-align: center;
  padding: 40px 16px;
  color: var(--text-muted);
  font-style: italic;
}

/* ==========================================================================
   DASHBOARD ARCHITECTURE & ACTIVITY FEED
   ========================================================================== */
.feature-list {
  display: flex;
  flex-direction: column;
  gap: 14px;
}

.feature-item {
  display: flex;
  align-items: flex-start;
  gap: 14px;
  padding: 14px;
  background: rgba(255, 255, 255, 0.02);
  border: 1px solid var(--line-subtle);
  border-radius: var(--radius-md);
  transition: all 0.2s ease;
}

.feature-item:hover {
  background: rgba(255, 255, 255, 0.04);
  border-color: var(--line-medium);
}

.feature-icon-badge {
  width: 36px;
  height: 36px;
  border-radius: var(--radius-sm);
  display: grid;
  place-items: center;
  flex-shrink: 0;
  font-size: 11px;
  font-weight: 800;
  font-family: var(--font-mono);
}

.feature-title {
  font-size: 13.5px;
  font-weight: 700;
  color: #fff;
  display: flex;
  align-items: center;
  gap: 8px;
}

.complexity-pill {
  font-family: var(--font-mono);
  font-size: 10px;
  font-weight: 700;
  padding: 2px 6px;
  border-radius: 4px;
  background: rgba(255, 255, 255, 0.06);
  color: var(--accent-teal-light);
}

.feature-desc {
  font-size: 12px;
  color: var(--text-secondary);
  margin-top: 3px;
  line-height: 1.5;
}

/* Activity Feed */
.activity-feed-wrap {
  display: flex;
  flex-direction: column;
  gap: 10px;
  max-height: 290px;
  overflow-y: auto;
  padding-right: 4px;
}

.activity-feed-wrap::-webkit-scrollbar { width: 5px; }
.activity-feed-wrap::-webkit-scrollbar-thumb { background: rgba(255, 255, 255, 0.12); border-radius: 9999px; }

.activity-item {
  display: flex;
  align-items: center;
  gap: 12px;
  padding: 10px 14px;
  background: rgba(255, 255, 255, 0.025);
  border: 1px solid var(--line-subtle);
  border-radius: var(--radius-md);
  font-size: 12.5px;
}

.activity-badge {
  width: 24px;
  height: 24px;
  border-radius: 50%;
  display: grid;
  place-items: center;
  flex-shrink: 0;
}

.activity-badge.route { background: rgba(59, 130, 246, 0.2); color: #60a5fa; }
.activity-badge.request { background: rgba(239, 68, 68, 0.2); color: #f87171; }
.activity-badge.dispatch { background: rgba(16, 185, 129, 0.2); color: #34d399; }
.activity-badge.system { background: rgba(148, 163, 184, 0.2); color: #cbd5e1; }

.activity-content {
  flex: 1;
  color: var(--text-secondary);
}

.activity-content strong {
  color: #fff;
}

.activity-time {
  font-family: var(--font-mono);
  font-size: 11px;
  color: var(--text-muted);
}

.quick-actions-bar {
  display: flex;
  gap: 12px;
  margin-top: 20px;
  flex-wrap: wrap;
}

/* ==========================================================================
   ACADEMIC DISCLAIMER & FOOTER
   ========================================================================== */
.disclaimer {
  display: flex;
  align-items: center;
  gap: 12px;
  padding: 14px 18px;
  background: rgba(255, 255, 255, 0.02);
  border: 1px solid var(--line-subtle);
  border-radius: var(--radius-md);
  color: var(--text-muted);
  font-size: 12px;
  margin-top: 32px;
  margin-bottom: 24px;
}

.disclaimer svg {
  width: 18px;
  height: 18px;
  flex-shrink: 0;
  color: var(--accent-amber);
}

footer {
  border-top: 1px solid var(--line-subtle);
  padding: 24px 32px;
  display: flex;
  align-items: center;
  justify-content: space-between;
  color: var(--text-muted);
  font-size: 12px;
  background: var(--bg-sidebar);
}

.footer-brand {
  font-weight: 700;
  color: var(--text-secondary);
  letter-spacing: 0.02em;
}

.footer-meta {
  display: flex;
  align-items: center;
  gap: 20px;
}

/* ==========================================================================
   RESPONSIVE MEDIA QUERIES
   ========================================================================== */
@media (max-width: 1100px) {
  .stats {
    grid-template-columns: repeat(2, 1fr);
  }
  .card-grid-2 {
    grid-template-columns: 1fr;
  }
  .stations-overview {
    grid-template-columns: 1fr;
  }
}

@media (max-width: 860px) {
  .app-sidebar {
    transform: translateX(-100%);
  }
  .app-sidebar.open {
    transform: translateX(0);
    box-shadow: 0 0 50px rgba(0, 0, 0, 0.8);
  }
  .app-main {
    margin-left: 0;
  }
  .mobile-toggle {
    display: grid;
  }
  .content-body {
    padding: 20px;
  }
  .app-header {
    padding: 0 20px;
  }
  .stats {
    grid-template-columns: 1fr;
  }
  footer {
    flex-direction: column;
    gap: 12px;
    align-items: flex-start;
    padding: 20px;
  }
}
)CSS";
