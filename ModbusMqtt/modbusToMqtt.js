const modbus = require('jsmodbus');
const net = require('net');
const mqtt = require('mqtt');

const brokerUrl = 'mqtt://test.mosquitto.org';
const clientMqtt = mqtt.connect(brokerUrl);

const topic1 = 'factory/line1/cnc1/temperature';
const topic2 = 'factory/line1/cnc1/vibration';

const socket = new net.Socket();
const options = { host: '127.0.0.1', port: 1502 }; // Modbus server IP & port
const clientModbus = new modbus.client.TCP(socket);

clientMqtt.on('connect', () => {
  console.log('Connected to MQTT Broker');
});

socket.on('connect', () => {
  console.log('Connected to Modbus Server');

  setInterval(() => {
    
    clientModbus.readHoldingRegisters(0, 2).then((resp) => {
      let temp = resp.response._body.valuesAsArray[0];
      let vibration = resp.response._body.valuesAsArray[1] / 1000; 

      console.log(`Read from Modbus -> Temp: ${temp}, Vibration: ${vibration}`);

      
      clientMqtt.publish(topic1, temp.toString());
      clientMqtt.publish(topic2, vibration.toString());
    }).catch((err) => {
      console.error('Modbus Read Error:', err);
    });
  }, 2000); 
});

socket.connect(options);
