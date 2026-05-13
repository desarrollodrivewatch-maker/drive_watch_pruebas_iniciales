const API_URL = 'https://drive-watch-pruebas-iniciales.onrender.com';

const btnLed1 = document.getElementById('btnLed1');
const btnLed2 = document.getElementById('btnLed2');
const btnLed3 = document.getElementById('btnLed3');
const message = document.getElementById('message');
const distanceValue = document.getElementById('distanceValue');

let state = {
  led1: false,
  led2: false,
  led3: false
};

async function loadState() {
  try {
    const response = await fetch(`${API_URL}/api/state`);
    const data = await response.json();

    if (!response.ok) {
      throw new Error(data.error || 'Error al cargar estado');
    }

    state = {
      led1: data.led1,
      led2: data.led2,
      led3: data.led3
    };

    renderButtons();
  } catch (error) {
    message.textContent = error.message;
  }
}

async function updateState(newState) {
  try {
    message.textContent = 'Actualizando...';

    const response = await fetch(`${API_URL}/api/state`, {
      method: 'PUT',
      headers: {
        'Content-Type': 'application/json'
      },
      body: JSON.stringify(newState)
    });

    const data = await response.json();

    if (!response.ok) {
      throw new Error(data.error || 'Error al actualizar estado');
    }

    state = {
      led1: data.led1,
      led2: data.led2,
      led3: data.led3
    };

    renderButtons();
    message.textContent = 'Estado actualizado correctamente.';
  } catch (error) {
    message.textContent = error.message;
  }
}

async function loadLatestSensor() {
  try {
    const response = await fetch(`${API_URL}/api/sensor/latest`);
    const data = await response.json();

    if (!data) {
      distanceValue.textContent = 'Sin datos';
      return;
    }

    distanceValue.textContent = `${Number(data.distance_cm).toFixed(1)} cm`;
  } catch (error) {
    distanceValue.textContent = 'Error';
  }
}

function renderButtons() {
  renderButton(btnLed1, state.led1);
  renderButton(btnLed2, state.led2);
  renderButton(btnLed3, state.led3);
}

function renderButton(button, isOn) {
  button.textContent = isOn ? 'Encendido' : 'Apagado';
  button.classList.toggle('on', isOn);
  button.classList.toggle('off', !isOn);
}

btnLed1.addEventListener('click', () => {
  updateState({
    ...state,
    led1: !state.led1
  });
});

btnLed2.addEventListener('click', () => {
  updateState({
    ...state,
    led2: !state.led2
  });
});

btnLed3.addEventListener('click', () => {
  updateState({
    ...state,
    led3: !state.led3
  });
});

loadState();
loadLatestSensor();

setInterval(loadState, 3000);
setInterval(loadLatestSensor, 3000);