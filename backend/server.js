require('dotenv').config();

const express = require('express');
const cors = require('cors');
const { createClient } = require('@supabase/supabase-js');

const app = express();

app.use(cors());
app.use(express.json());

const PORT = process.env.PORT || 3000;

const supabaseUrl = process.env.SUPABASE_URL;
const supabaseServiceRoleKey = process.env.SUPABASE_SERVICE_ROLE_KEY;
const deviceApiKey = process.env.DEVICE_API_KEY;

if (!supabaseUrl || !supabaseServiceRoleKey || !deviceApiKey) {
  console.error('Faltan variables de entorno.');
  process.exit(1);
}

const supabase = createClient(supabaseUrl, supabaseServiceRoleKey);

function validateDeviceKey(req, res, next) {
  const receivedKey = req.headers['x-device-key'];

  if (!receivedKey || receivedKey !== deviceApiKey) {
    return res.status(401).json({
      error: 'No autorizado'
    });
  }

  next();
}

app.get('/', (req, res) => {
  res.json({
    message: 'API funcionando correctamente'
  });
});

app.get('/api/state', async (req, res) => {
  try {
    const { data, error } = await supabase
      .from('device_state')
      .select('id, led1, led2, led3, updated_at')
      .eq('id', 1)
      .single();

    if (error) {
      return res.status(500).json({ error: error.message });
    }

    res.json(data);
  } catch (err) {
    res.status(500).json({
      error: 'Error interno del servidor'
    });
  }
});

app.put('/api/state', async (req, res) => {
  try {
    const { led1, led2, led3 } = req.body;

    if (
      typeof led1 !== 'boolean' ||
      typeof led2 !== 'boolean' ||
      typeof led3 !== 'boolean'
    ) {
      return res.status(400).json({
        error: 'led1, led2 y led3 deben ser booleanos'
      });
    }

    const { data, error } = await supabase
      .from('device_state')
      .update({
        led1,
        led2,
        led3,
        updated_at: new Date().toISOString()
      })
      .eq('id', 1)
      .select()
      .single();

    if (error) {
      return res.status(500).json({ error: error.message });
    }

    res.json(data);
  } catch (err) {
    res.status(500).json({
      error: 'Error interno del servidor'
    });
  }
});

app.get('/api/sensor/latest', async (req, res) => {
  try {
    const { data, error } = await supabase
      .from('sensor_readings')
      .select('id, distance_cm, created_at')
      .order('created_at', { ascending: false })
      .limit(1)
      .maybeSingle();

    if (error) {
      return res.status(500).json({ error: error.message });
    }

    res.json(data || null);
  } catch (err) {
    res.status(500).json({
      error: 'Error interno del servidor'
    });
  }
});

app.post('/api/sensor', validateDeviceKey, async (req, res) => {
  try {
    const { distance_cm } = req.body;

    if (typeof distance_cm !== 'number' || distance_cm < 0) {
      return res.status(400).json({
        error: 'distance_cm debe ser un número positivo'
      });
    }

    const { data, error } = await supabase
      .from('sensor_readings')
      .insert({
        distance_cm
      })
      .select()
      .single();

    if (error) {
      return res.status(500).json({ error: error.message });
    }

    res.status(201).json(data);
  } catch (err) {
    res.status(500).json({
      error: 'Error interno del servidor'
    });
  }
});

app.listen(PORT, () => {
  console.log(`Servidor iniciado en puerto ${PORT}`);
});