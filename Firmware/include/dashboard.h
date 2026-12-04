#pragma once

constexpr char dashboardHtml[] = R"HTML(
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>DriveWire</title>

  <style>
    * {
      -webkit-user-select: none;
      user-select: none;
      -webkit-touch-callout: none;
      -webkit-tap-highlight-color: transparent;
    }

    body {
      margin: 0;
      font-family: system-ui, sans-serif;
    }

    main {
      box-sizing: border-box;
      width: 100%;
      max-width: 42rem;
      margin: 0 auto;
      padding: 0.75rem;
      display: grid;
      grid-template-columns: minmax(0, 1fr);
      gap: 0.75rem;
    }

    h1 {
      margin: 0;
      font-size: clamp(1.5rem, 6vw, 2rem);
    }

    .drive-controls, .telemetry {
      min-width: 0;
      display: grid;
      gap: 0.75rem;
    }

    .telemetry-summary {
      display: grid;
      grid-template-columns: repeat(3, minmax(0, 1fr));
      gap: 0.5rem;
      margin: 0;
    }

    .telemetry-summary dt {
      font-size: 0.85rem;
      color: #465c66;
    }

    .telemetry-summary dd {
      margin: 0.25rem 0 0;
      font-size: clamp(1rem, 3.5vw, 1.5rem);
      font-weight: 650;
      font-variant-numeric: tabular-nums;
    }

    .secondary-telemetry {
      display: grid;
      grid-template-columns: repeat(2, minmax(0, 1fr));
      gap: 0.5rem;
    }

    .telemetry-panel {
      min-width: 0;
      padding: 0.5rem 0.75rem;
      border: 1px solid #dce4e7;
      border-radius: 0.5rem;
      background: #f6f9fa;
    }

    .telemetry-readout {
      display: flex;
      flex-wrap: wrap;
      justify-content: space-between;
      gap: 0.125rem 0.5rem;
      margin: 0;
    }

    .telemetry-readout strong {
      font-variant-numeric: tabular-nums;
    }

    .telemetry-plot {
      display: block;
      width: 100%;
      height: clamp(6rem, 19vh, 10rem);
      margin-top: 0.375rem;
      font-size: 11px;
    }

    .secondary-telemetry .telemetry-plot {
      height: clamp(4.5rem, 12vh, 6rem);
    }

    #pwm-plot {
      height: clamp(4rem, 12vh, 5.5rem);
      font-size: 11px;
    }

    .pwm-values {
      display: flex;
      gap: 0.75rem;
      font-size: 0.85rem;
      font-variant-numeric: tabular-nums;
    }

    .pwm-left {
      color: #305ca8;
    }

    .pwm-right {
      color: #a14c55;
    }

    button {
      padding: 0.5rem;
      font: inherit;
      font-size: clamp(1rem, 4.5vw, 1.25rem);
      font-weight: 600;
    }

    #boost {
      min-height: 3rem;
      touch-action: manipulation;
    }

    #boost[aria-pressed="true"] {
      background: #f59e0b;
      color: #171717;
    }

    .drive-pad {
      display: grid;
      min-height: clamp(14rem, 43vh, 23rem);
      min-height: clamp(14rem, 43dvh, 23rem);
      grid-template-areas:
        "forward-left forward forward-right"
        "left stop right"
        "reverse-left reverse reverse-right";
      grid-template-columns: repeat(3, minmax(0, 1fr));
      grid-template-rows: repeat(3, minmax(3.5rem, 1fr));
      gap: 0.5rem;
    }

    .drive-pad button {
      touch-action: none;
    }

    .drive-pad button[data-active] {
      background: #087b75;
      color: white;
    }

    @media (min-width: 56rem) {
      main {
        max-width: 84rem;
        padding: clamp(1rem, 2vw, 1.75rem);
        grid-template-columns: minmax(19rem, 4fr) minmax(0, 6fr);
        gap: 1rem 1.25rem;
      }

      h1 {
        grid-column: 1 / -1;
        font-size: clamp(2rem, 3vw, 2.75rem);
      }

      .drive-controls {
        grid-template-rows: auto 1fr auto;
      }

      .telemetry {
        align-content: start;
      }

      .drive-controls button {
        font-size: clamp(1.2rem, 1.7vw, 1.5rem);
      }

      .telemetry-panel {
        padding: 0.625rem 0.875rem;
      }

      .telemetry-summary dt {
        font-size: 0.95rem;
      }

      .telemetry-summary dd {
        font-size: clamp(1.6rem, 2.1vw, 2rem);
      }

      .telemetry-readout {
        font-size: 1.1rem;
      }

      .telemetry-plot {
        font-size: 13px;
      }
    }

    @media (min-width: 56rem) and (min-height: 36rem) {
      .drive-pad {
        min-height: clamp(14rem, 50vh, 26rem);
      }

      .telemetry-plot {
        height: clamp(8rem, 27vh, 16rem);
      }

      .secondary-telemetry .telemetry-plot {
        height: clamp(5rem, 15vh, 9rem);
      }
    }

    @media (min-width: 56rem) and (max-height: 36rem) {
      .drive-controls {
        align-self: start;
        grid-template-rows: auto auto auto;
      }

      .drive-controls button {
        padding: 0.35rem;
        font-size: 1rem;
      }

      .drive-pad {
        min-height: clamp(12rem, 40vh, 14rem);
      }
    }

    .drive-pad kbd, #boost kbd {
      display: none;
    }

    @media (hover: hover) and (pointer: fine) {
      .drive-pad kbd {
        display: block;
        margin-top: 0.25em;
        font-size: 0.75em;
      }

      #boost kbd {
        display: inline;
        margin-left: 0.5em;
        font-size: 0.75em;
      }
    }
  </style>
</head>

<body>
  <main>
    <h1>DriveWire</h1>
    <section class="drive-controls" aria-label="Drive controls">
      <button id="boost" type="button" aria-pressed="false" aria-keyshortcuts="B"><span id="boost-label">Boost off</span> <kbd>B</kbd></button>

      <div class="drive-pad">
        <button type="button" style="grid-area: forward-left" data-route="/forward-left">Forward Left <kbd>Q</kbd></button>
        <button type="button" style="grid-area: forward" data-route="/forward">Forward <kbd>W</kbd></button>
        <button type="button" style="grid-area: forward-right" data-route="/forward-right">Forward Right <kbd>E</kbd></button>
        <button type="button" style="grid-area: left" data-route="/pivot-left">Pivot Left <kbd>A</kbd></button>
        <button type="button" style="grid-area: stop" id="stop">Stop <kbd>Space</kbd></button>
        <button type="button" style="grid-area: right" data-route="/pivot-right">Pivot Right <kbd>D</kbd></button>
        <button type="button" style="grid-area: reverse-left" data-route="/reverse-left">Reverse Left <kbd>Z</kbd></button>
        <button type="button" style="grid-area: reverse" data-route="/reverse">Reverse <kbd>S</kbd></button>
        <button type="button" style="grid-area: reverse-right" data-route="/reverse-right">Reverse Right <kbd>C</kbd></button>
      </div>

      <div class="telemetry-panel">
        <div class="telemetry-readout">
          <span>Motor drive PWM</span>
          <span id="pwm-braking" hidden>Braking</span>
          <span class="pwm-values">
            <span class="pwm-left">L <strong id="left-pwm">—</strong></span>
            <span class="pwm-right">R <strong id="right-pwm">—</strong></span>
          </span>
        </div>
        <canvas class="telemetry-plot" id="pwm-plot" role="img" aria-label="Left and right motor drive PWM over the last 30 seconds"></canvas>
      </div>
    </section>

    <section class="telemetry" aria-label="Live telemetry">
      <dl class="telemetry-summary">
        <div class="telemetry-panel">
          <dt>Battery power</dt>
          <dd id="battery-power">—</dd>
        </div>
        <div class="telemetry-panel">
          <dt>Left motor</dt>
          <dd id="left-motor-temp">—</dd>
        </div>
        <div class="telemetry-panel">
          <dt>Right motor</dt>
          <dd id="right-motor-temp">—</dd>
        </div>
      </dl>

      <div class="telemetry-panel">
        <p class="telemetry-readout">Battery current <strong id="battery-current">—</strong></p>
        <canvas class="telemetry-plot" id="current-plot" role="img" aria-label="Battery current in milliamps over the last 30 seconds"></canvas>
      </div>

      <div class="secondary-telemetry">
        <div class="telemetry-panel">
          <p class="telemetry-readout">Battery voltage <strong id="battery-voltage">—</strong></p>
          <canvas class="telemetry-plot" id="voltage-plot" role="img" aria-label="Battery voltage in volts over the last 30 seconds"></canvas>
        </div>
        <div class="telemetry-panel">
          <p class="telemetry-readout">Distance <strong id="distance">—</strong></p>
          <canvas class="telemetry-plot" id="distance-plot" role="img" aria-label="Forward distance in centimeters over the last 30 seconds"></canvas>
        </div>
      </div>
    </section>
  </main>

  <script>
    const driveButtons = document.querySelectorAll('[data-route]');
    const heldKeys = new Set();
    const diagonalRoutes = {
      KeyQ: '/forward-left',
      KeyE: '/forward-right',
      KeyZ: '/reverse-left',
      KeyC: '/reverse-right'
    };
    const directionKeys = new Set(['KeyW', 'KeyA', 'KeyS', 'KeyD', ...Object.keys(diagonalRoutes)]);

    let activePointer = null;
    let activeRoute = null;
    let repeatTimer = null;
    let pendingDrive = null;
    let stopping = false;

    function sendDrive() {
      if (activeRoute === null || pendingDrive || stopping) return;

      pendingDrive = fetch(activeRoute, { method: 'POST' })
        .catch(error => console.error(error))
        .finally(() => {
          pendingDrive = null;
        });
    }

    async function sendStop() {
      if (stopping) return;

      stopping = true;

      try {
        await pendingDrive;
        await fetch('/stop', { method: 'POST' });
      } catch (error) {
        console.error(error);
      } finally {
        stopping = false;
        sendDrive();
      }
    }

    function setDriveRoute(route) {
      if (activeRoute === route) return;

      activeRoute = route;
      for (const button of driveButtons) {
        button.toggleAttribute('data-active', button.dataset.route === route);
      }

      if (route === null) {
        clearInterval(repeatTimer);
        repeatTimer = null;
        sendStop();
      } else {
        sendDrive();
        if (repeatTimer === null) repeatTimer = setInterval(sendDrive, 100);
      }
    }

    function stopDriving() {
      activePointer = null;
      heldKeys.clear();
      if (activeRoute === null) sendStop();
      else setDriveRoute(null);
    }

    function releaseDirection(event) {
      if (event.pointerId === activePointer) stopDriving();
    }

    for (const button of driveButtons) {
      const route = button.dataset.route;

      button.addEventListener('pointerdown', event => {
        if (activePointer !== null || heldKeys.size || event.button !== 0) return;

        button.setPointerCapture(event.pointerId);
        activePointer = event.pointerId;
        setDriveRoute(route);
      });

      button.addEventListener('pointerup', releaseDirection);
      button.addEventListener('pointercancel', releaseDirection);
      button.addEventListener('lostpointercapture', releaseDirection);
    }

    function keyboardRoute() {
      let diagonal = null;
      for (const key of heldKeys) {
        if (diagonalRoutes[key]) diagonal = diagonalRoutes[key];
      }
      if (diagonal) return diagonal;

      const forward = Number(heldKeys.has('KeyW')) - Number(heldKeys.has('KeyS'));
      const right = Number(heldKeys.has('KeyD')) - Number(heldKeys.has('KeyA'));

      if (forward === 0 && right === 0) return null;

      const turn = right > 0 ? 'right' : 'left';
      if (forward === 0) return `/pivot-${turn}`;

      const direction = forward > 0 ? 'forward' : 'reverse';
      return right === 0 ? `/${direction}` : `/${direction}-${turn}`;
    }

    window.addEventListener('keydown', event => {
      if (event.altKey || event.ctrlKey || event.metaKey) return;

      if (event.code === 'KeyB') {
        event.preventDefault();
        if (!event.repeat) toggleBoost();
        return;
      }

      if (event.code === 'Space') {
        event.preventDefault();
        if (!event.repeat) stopDriving();
        return;
      }

      if (!directionKeys.has(event.code) || activePointer !== null) return;

      event.preventDefault();
      if (event.repeat) return;

      heldKeys.add(event.code);
      setDriveRoute(keyboardRoute());
    });

    window.addEventListener('keyup', event => {
      if (heldKeys.delete(event.code)) setDriveRoute(keyboardRoute());
    });

    document.getElementById('stop').addEventListener('click', stopDriving);

    window.addEventListener('blur', () => {
      if (activePointer !== null || heldKeys.size) stopDriving();
    });

    document.addEventListener('visibilitychange', () => {
      if (document.hidden && (activePointer !== null || heldKeys.size)) stopDriving();
    });

    const boostButton = document.getElementById('boost');
    const boostLabel = document.getElementById('boost-label');

    async function toggleBoost() {
      if (boostButton.disabled) return;

      const enabled = boostButton.getAttribute('aria-pressed') !== 'true';
      boostButton.disabled = true;

      try {
        const response = await fetch(`/boost?enabled=${enabled ? 1 : 0}`, {
          method: 'POST'
        });

        if (!response.ok) {
          throw new Error(`Boost request failed (${response.status})`);
        }

        boostButton.setAttribute('aria-pressed', String(enabled));
        boostLabel.textContent = enabled ? 'Boost armed' : 'Boost off';
      } catch (error) {
        boostLabel.textContent = 'Boost request failed';
        console.error(error);
      } finally {
        boostButton.disabled = false;
      }
    }

    boostButton.addEventListener('pointerup', event => {
      if (event.button === 0) toggleBoost();
    });

    boostButton.addEventListener('click', event => {
      if (event.detail === 0) toggleBoost();
    });

    const telemetryPlots = [
      {
        key: 'currentMa',
        readout: document.getElementById('battery-current'),
        canvas: document.getElementById('current-plot'),
        unit: 'mA',
        color: '#087b75',
        bounds: readings => [
          Math.floor(Math.min(0, ...readings) / 50) * 50,
          Math.ceil(Math.max(50, ...readings) / 50) * 50
        ]
      },
      {
        key: 'batteryVoltageV',
        readout: document.getElementById('battery-voltage'),
        canvas: document.getElementById('voltage-plot'),
        unit: 'V',
        color: '#305ca8',
        bounds: readings => readings.length ? [
          Math.floor((Math.min(...readings) - 0.1) * 2) / 2,
          Math.ceil((Math.max(...readings) + 0.1) * 2) / 2
        ] : [0, 1]
      },
      {
        key: 'distanceMm',
        readout: document.getElementById('distance'),
        canvas: document.getElementById('distance-plot'),
        unit: 'cm',
        scale: 0.1,
        decimals: 1,
        color: '#8a4e12',
        bounds: readings => [0, Math.ceil(Math.max(25, ...readings) / 25) * 25]
      },
      {
        canvas: document.getElementById('pwm-plot'),
        bounds: () => [-255, 255],
        step: true,
        traces: [
          { key: 'leftPwm', readout: document.getElementById('left-pwm'), decimals: 0, color: '#305ca8' },
          { key: 'rightPwm', readout: document.getElementById('right-pwm'), decimals: 0, color: '#a14c55', dashed: true }
        ]
      }
    ];
    const pwmBraking = document.getElementById('pwm-braking');
    const batteryPower = document.getElementById('battery-power');
    const motorTemperatures = [
      { key: 'leftMotorTemp', readout: document.getElementById('left-motor-temp'), history: [] },
      { key: 'rightMotorTemp', readout: document.getElementById('right-motor-temp'), history: [] }
    ];
    const temperatureWindowMs = 3000;
    const telemetryHistory = [];
    const plotWindowMs = 30000;

    function updateSummary(telemetry, now) {
      const powerMw = telemetry?.powerMw;
      batteryPower.textContent = Number.isFinite(powerMw) ? `${(powerMw / 1000).toFixed(2)} W` : '—';

      for (const { key, readout, history } of motorTemperatures) {
        const temperature = telemetry?.[key];
        if (!Number.isFinite(temperature)) {
          history.length = 0;
          readout.textContent = '—';
          continue;
        }

        history.push({ time: now, value: temperature });
        while (history[0].time < now - temperatureWindowMs) {
          history.shift();
        }

        const total = history.reduce((sum, sample) => sum + sample.value, 0);
        readout.textContent = `${(total / history.length).toFixed(1)} °C`;
      }
    }

    function recordTelemetry(telemetry) {
      const now = performance.now();
      const sample = { time: now };
      updateSummary(telemetry, now);
      pwmBraking.hidden = telemetry?.brake !== true && telemetry?.brake !== 1;

      for (const plot of telemetryPlots) {
        const suffix = plot.unit ? ` ${plot.unit}` : '';
        for (const { key, readout, scale = 1, decimals = 2 } of plot.traces ?? [plot]) {
          const value = telemetry?.[key];
          const displayValue = Number.isFinite(value) ? value * scale : null;
          sample[key] = displayValue;
          readout.textContent = displayValue === null ? '—' : `${displayValue.toFixed(decimals)}${suffix}`;
        }
      }

      telemetryHistory.push(sample);
      while (telemetryHistory[0].time < now - plotWindowMs) {
        telemetryHistory.shift();
      }

      for (const plot of telemetryPlots) drawTelemetryPlot(plot, now);
    }

    function drawTelemetryPlot(plot, now) {
      const { canvas, key, unit, bounds, step = false, traces = [plot] } = plot;
      const plotContext = canvas.getContext('2d');
      if (!plotContext) return;

      const width = canvas.clientWidth;
      const height = canvas.clientHeight;
      const pixelRatio = window.devicePixelRatio || 1;
      const pixelWidth = Math.round(width * pixelRatio);
      const pixelHeight = Math.round(height * pixelRatio);
      if (canvas.width !== pixelWidth || canvas.height !== pixelHeight) {
        canvas.width = pixelWidth;
        canvas.height = pixelHeight;
      }

      const axisFontSize = Number.parseFloat(getComputedStyle(canvas).fontSize);
      const left = Math.ceil(axisFontSize * 50 / 11);
      const right = width - 10;
      const top = Math.ceil(axisFontSize / 2) + 3;
      const bottom = height - axisFontSize - 10;
      const timeLabelY = bottom + axisFontSize + 2;
      if (right <= left || bottom <= top) return;

      const oldestTime = now - plotWindowMs;
      const readings = key ? telemetryHistory.map(sample => sample[key]).filter(Number.isFinite) : [];
      const [min, max] = bounds(readings);
      const xAt = time => left + (time - oldestTime) / plotWindowMs * (right - left);
      const yAt = value => bottom - (value - min) / (max - min) * (bottom - top);

      plotContext.setTransform(pixelRatio, 0, 0, pixelRatio, 0, 0);
      plotContext.clearRect(0, 0, width, height);
      plotContext.font = `${axisFontSize}px system-ui, sans-serif`;
      plotContext.fillStyle = '#465c66';
      plotContext.strokeStyle = '#d5e0e4';
      plotContext.lineWidth = 1;
      plotContext.textAlign = 'right';
      plotContext.textBaseline = 'middle';

      plotContext.beginPath();
      for (const value of [min, (min + max) / 2, max]) {
        const y = yAt(value);
        plotContext.moveTo(left, y);
        plotContext.lineTo(right, y);
        plotContext.fillText(unit ? `${value} ${unit}` : String(value), left - 5, y);
      }
      plotContext.stroke();

      plotContext.textAlign = 'left';
      plotContext.fillText('−30 s', left, timeLabelY);
      if (right - left >= 120) {
        plotContext.textAlign = 'center';
        plotContext.fillText('−15 s', (left + right) / 2, timeLabelY);
      }
      plotContext.textAlign = 'right';
      plotContext.fillText('Now', right, timeLabelY);

      for (const trace of traces) drawTelemetryTrace(plotContext, trace, xAt, yAt, step);
    }

    function drawTelemetryTrace(plotContext, { key, color, dashed }, xAt, yAt, step) {
      plotContext.strokeStyle = color;
      plotContext.lineWidth = 2;
      if (dashed) plotContext.setLineDash([4, 3]);
      plotContext.beginPath();
      let previousTime = null;
      let previousY;

      for (const sample of telemetryHistory) {
        const value = sample[key];
        if (value === null) {
          previousTime = null;
          continue;
        }

        const x = xAt(sample.time);
        const y = yAt(value);
        if (previousTime === null || sample.time - previousTime > 1000) {
          plotContext.moveTo(x, y);
        } else {
          if (step) plotContext.lineTo(x, previousY);
          plotContext.lineTo(x, y);
        }
        previousTime = sample.time;
        previousY = y;
      }

      plotContext.stroke();
      if (dashed) plotContext.setLineDash([]);

      const latestSample = telemetryHistory[telemetryHistory.length - 1];
      if (!step && latestSample[key] !== null) {
        plotContext.fillStyle = color;
        plotContext.beginPath();
        plotContext.arc(xAt(latestSample.time), yAt(latestSample[key]), 3, 0, Math.PI * 2);
        plotContext.fill();
      }
    }

    async function updateTelemetry() {
      const request = new AbortController();
      const timeout = setTimeout(() => request.abort(), 1000);
      let telemetry = null;

      try {
        const response = await fetch('/telemetry', {
          cache: 'no-store',
          signal: request.signal
        });

        if (!response.ok) throw new Error(`Telemetry request failed (${response.status})`);

        telemetry = await response.json();
      } catch {
        telemetry = null;
      } finally {
        clearTimeout(timeout);
        setTimeout(updateTelemetry, 100);
      }

      recordTelemetry(telemetry);
    }

    updateTelemetry();
  </script>
</body>
</html>
)HTML";
