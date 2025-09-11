const mqtt = require('mqtt');
const brokerUrl = 'mqtt://test.mosquitto.org';

const client = mqtt.connect(brokerUrl);

const topics = [
    'factory/line1/cnc1/temperature',
    'factory/line1/cnc1/vibration'
];

client.on('connect', () => {
    console.log("Connected to broker");
    client.subscribe(topics, (err) => {
        if (!err) {
            console.log("Subscribed to topics");
        } else {
            console.log("Failed to subscribe");
        }
    });
});

client.on('message', (topic, message) => {
    console.log("Message received:", message.toString());
    const value = parseFloat(message.toString());

    if (topic.includes('temperature')) {
        console.log("Temperature:", value);
    }
    if (topic.includes('vibration')) {
        console.log("Vibration:", value);
    }
});
