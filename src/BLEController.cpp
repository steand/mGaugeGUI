#include "BLEController.h"
#include <QTimer>

// UUID usługi i charakterystyki
const QString TARGET_DEVICE_NAME = "ESPTestBLE";
const QString SERVICE_UUID = "a05fde7e-bacb-40b9-9856-efb85cdb8f66";
const QString CHARACTERISTIC_UUID = "eb99eb2b-048a-4fa7-a81f-4f62ca333f07";


BLEController::BLEController(QObject *parent)
    : QObject{parent}
{}

void BLEController::startBLE()
{
    discoveryAgent = new QBluetoothDeviceDiscoveryAgent(this);
    connect(discoveryAgent, &QBluetoothDeviceDiscoveryAgent::deviceDiscovered, this, &BLEController::deviceDiscovered);
    connect(discoveryAgent, &QBluetoothDeviceDiscoveryAgent::finished, this, &BLEController::scanFinished);

    discoveryAgent->start();
}

void BLEController::stopBLE()
{

    discoveryAgent->stop();
    controller->disconnectFromDevice();

}

void BLEController::deviceDiscovered(const QBluetoothDeviceInfo &device)
{
    qDebug() << "Discovered device:" << device.name() << device.address().toString();

    if (device.name() == TARGET_DEVICE_NAME) {
        qDebug() << "Target device found.";
        discoveryAgent->stop();

        controller = QLowEnergyController::createCentral(device, this);
        connect(controller, &QLowEnergyController::connected, this, &BLEController::deviceConnected);
        connect(controller, &QLowEnergyController::disconnected, this, &BLEController::deviceDisconnected);
        connect(controller, &QLowEnergyController::serviceDiscovered, this, &BLEController::serviceDiscovered);
        connect(controller, &QLowEnergyController::discoveryFinished, this, &BLEController::serviceScanDone);
        connect(controller, &QLowEnergyController::errorOccurred, this, &BLEController::onError);
        connect(controller, &QLowEnergyController::stateChanged, this, &BLEController::onStateChanged);

        controller->connectToDevice();
    }
}

void BLEController::scanFinished()
{
    qDebug() << "Device scan finished.";
    if (!controller) {
        qDebug() << "Target device not found.";
        emit deviceNotFound();
    }
}

void BLEController::deviceConnected()
{
    qDebug() << "Connected to device.";
    controller->discoverServices();
    emit deviceConnect();
}

void BLEController::deviceDisconnected()
{
    qDebug() << "Disconnected from device.";
    emit conectionLost();
}

void BLEController::serviceDiscovered(const QBluetoothUuid &newService)
{
    qDebug() << "Service discovered:" << newService.toString();
}

void BLEController::serviceScanDone()
{
    qDebug() << "Service scan done.";
    service = controller->createServiceObject(QBluetoothUuid(SERVICE_UUID), this);
    if (!service) {
        qDebug() << "Service not found.";
        return;
    }

    qDebug() << "Creating service object: " << service->serviceUuid();

    connect(service, &QLowEnergyService::stateChanged, this, [this](const QLowEnergyService::ServiceState &newState){
        qDebug() << "State changed to: " << newState;
        if (newState == QLowEnergyService::RemoteServiceDiscovered) {
            characteristic = service->characteristic(QBluetoothUuid(CHARACTERISTIC_UUID));






            qDebug() << "Characteristic: " << characteristic.uuid();
            if (!characteristic.isValid()) {
                qDebug() << "Characteristic not found.";
                return;
            }

            service->readCharacteristic(characteristic);


            auto m_notificationDesc = characteristic.descriptor(QBluetoothUuid::DescriptorType::ClientCharacteristicConfiguration);

            if (m_notificationDesc.isValid())
            {
                qDebug() <<"The notification descriptor is valid";
                qDebug() << "Desc UUID: " << m_notificationDesc.uuid().toString();
                qDebug()  << m_notificationDesc.type();

                // Reset the value of the notification descriptor ?!
                // This might interfere with onConfirmedDescriptorWriteUwb
                // m_service->writeDescriptor(m_notificationDesc, UWB::BLE_DISABLE_NOTIFICATIONS);

                emit serviceConnect();
                service->writeDescriptor(m_notificationDesc, QByteArray::fromHex("0100") );
            } else {
                qDebug() << "no valid Descriptor";
            }




        }
    });

    connect(service, &QLowEnergyService::characteristicRead, this, &BLEController::characteristicChanged);
    connect(service, &QLowEnergyService::characteristicChanged, this, &BLEController::characteristicChanged);
    service->discoverDetails();
}

void BLEController::characteristicChanged(const QLowEnergyCharacteristic &characteristic, const QByteArray &value)
{
    if (characteristic.uuid() == QBluetoothUuid(CHARACTERISTIC_UUID)) {
        emit espData(value);
    }
}

void BLEController::onError(QLowEnergyController::Error error)
{
    qCritical() << "Controller Error:" << error
                << "Reason:" << controller->errorString();
}

void BLEController::onStateChanged(QLowEnergyController::ControllerState state)
{
    switch (state) {
    case QLowEnergyController::ConnectedState:
        qDebug() << "State Changed: Connected! ";
        // Start the next step: Service Discovery
        // controller->discoverServices();
        break;

    case QLowEnergyController::UnconnectedState:
        qDebug() << "State Changed: Unconnected.";
        // This covers the onDisconnected() case as well
        // You can initiate a reconnect here if desired
        emit deviceUnconnected();
        break;

    case QLowEnergyController::ConnectingState:
        qDebug() << "State Changed: Connecting...";
        break;

    case QLowEnergyController::DiscoveringState:
        qDebug() << "State Changed: Discovering Services...";
        break;

    // ... and other states like DiscoveredState, ClosingState

    default:
        // Handle other states
        break;
    }
}
