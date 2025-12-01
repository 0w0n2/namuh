// MqttPanel.tsx
import React, { useEffect, useRef, useState } from "react";
import mqtt, { MqttClient } from "mqtt";

type LogEntry = {
  ts: string;
  topic: string;
  payload: string;
  parsed?: any;
};

export default function MqttPanel() {
  const brokerUrl = "wss://buriburi.monster:9001";
  const baseTopic = "buriburi";

  const tSendAll = `${baseTopic}/robot/all/command`;
  const tSendRobot = `${baseTopic}/robot/1/command`;
  const tJoint = `${baseTopic}/robot/joint`;
  const tEvent = `${baseTopic}/robot/event`;

  const [connected, setConnected] = useState(false);

  const clientRef = useRef<MqttClient | null>(null);

  const [sendLog, setSendLog] = useState<LogEntry[]>([]);
  const [statusLog, setStatusLog] = useState<LogEntry[]>([]);
  const [frontLog, setFrontLog] = useState<LogEntry[]>([]);

  const now = () => new Date().toLocaleString();
  const MAX_LOG = 500;

  const push = (setter: any, entry: LogEntry) => {
    setter((prev: LogEntry[]) => [entry, ...prev].slice(0, MAX_LOG));
  };

  const handleIncoming = (topic: string, payloadRaw: string) => {
    let parsed;
    try {
      parsed = JSON.parse(payloadRaw);
    } catch {}

    const entry = { ts: now(), topic, payload: payloadRaw, parsed };

    if (topic.includes("/joint")) {
      push(setFrontLog, entry);
    } else if (topic.includes("/event")) {
      push(setStatusLog, entry);
    } else if (topic.includes("/command")) {
      push(setSendLog, entry);
    } else {
      push(setStatusLog, entry);
    }
  };

  // ======================
  //  AUTO CONNECT
  // ======================
  useEffect(() => {
    const client = mqtt.connect(brokerUrl, {
        clientId: "frontend-web",
        reconnectPeriod: 2000,
    });

    clientRef.current = client;

    client.on("connect", () => {
      setConnected(true);
      const topics = [tSendAll, tSendRobot, tJoint, tEvent];
      client.subscribe(topics, { qos: 0 });

      push(setStatusLog, {
        ts: now(),
        topic: "mqtt",
        payload: "connected + auto-subscribed",
      });
    });

    client.on("reconnect", () => {
      setConnected(false);
      push(setStatusLog, { ts: now(), topic: "mqtt", payload: "reconnecting..." });
    });

    client.on("close", () => {
      setConnected(false);
      push(setStatusLog, { ts: now(), topic: "mqtt", payload: "connection closed" });
    });

    client.on("error", (err) => {
      push(setStatusLog, { ts: now(), topic: "mqtt/error", payload: String(err) });
    });

    client.on("message", (topic, buf) => {
      handleIncoming(topic, buf.toString());
    });

    return () => {
      client.end(true);
    };
  }, []);

  // ======================
  //  LOG PANEL COMPONENT
  // ======================
  const LogBox = ({
    title,
    logs,
    onClear,
  }: {
    title: string;
    logs: LogEntry[];
    onClear: () => void;
  }) => (
    <div className="border border-gray-200 rounded-xl flex flex-col h-[35vh]">
      <div className="flex items-center justify-between px-4 py-3">
        <span className="font-semibold">{title}</span>
        <button onClick={onClear} className="text-sm text-gray-500 hover:text-gray-700">
          Clear
        </button>
      </div>

      <div className="flex-1 overflow-auto bg-black text-green-300 p-3 font-mono text-sm rounded-b-xl">
        {logs.length === 0 ? (
          <div className="text-gray-400">no messages</div>
        ) : (
          logs.map((l, idx) => (
            <div key={idx} className="pb-3 mb-3 border-b border-gray-700">
              <div className="text-xs text-gray-400">{l.ts} • {l.topic}</div>
              <div className="mt-1 whitespace-pre-wrap">
                {l.parsed ? (
                  <pre>{JSON.stringify(l.parsed, null, 2)}</pre>
                ) : (
                  l.payload
                )}
              </div>
            </div>
          ))
        )}
      </div>
    </div>
  );

  return (
    <div className="h-full">
      <div className="flex items-center mb-4 gap-3">
        <h1 className="text-xl font-bold">MQTT Logs</h1>
        <span
          className={
            "px-3 py-1 text-sm rounded-full " +
            (connected
              ? "bg-green-100 text-green-800"
              : "bg-red-100 text-red-700")
          }
        >
          {connected ? "connected" : "disconnected"}
        </span>
      </div>

      <div className="grid grid-cols-3 gap-6">
        <LogBox title="Send Backend" logs={sendLog} onClear={() => setSendLog([])} />
        <LogBox title="Status" logs={statusLog} onClear={() => setStatusLog([])} />
        <LogBox title="Recv FrontEnd (joint)" logs={frontLog} onClear={() => setFrontLog([])} />
      </div>
    </div>
  );
}
