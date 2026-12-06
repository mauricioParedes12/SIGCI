import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

ApplicationWindow {
    id: root
    required property var inventory
    width: 1280; height: 800
    minimumWidth: 900; minimumHeight: 600
    visible: true
    title: "SIGCI · Gestión de inventarios"
    Material.theme: Material.Dark
    Material.accent: Material.Blue
    Material.primary: Material.BlueGrey
    color: "#0b1220"
    property int pagina: 0
    property int fila: -1
    property var elegido: ({})
    readonly property color panel: "#151f30"
    readonly property color borde: "#29394e"
    readonly property color suave: "#a3b3c9"
    function limpiarSeleccion() { fila = -1; elegido = ({}) }
    function abrirProducto(p) {
        inventory.limpiarMensaje()
        if (!inventory.categorias.length || !inventory.proveedores.length) {
            aviso.open(); return
        }
        productoDialog.registro = p || ({})
        pcodigo.text = p ? p.codigo : ""
        pnombre.text = p ? p.nombre : ""
        pdescripcion.text = p ? p.descripcion : ""
        pprecio.text = p ? p.precioTexto : "0.00"
        pminimo.text = p ? String(p.stock_minimo) : "0"
        pcat.currentIndex = p ? pcat.indexOfValue(p.categoria_id) : 0
        pprov.currentIndex = p ? pprov.indexOfValue(p.proveedor_id) : 0
        productoDialog.open()
    }
    function abrirCatalogo(esProveedor, registro) {
        inventory.limpiarMensaje()
        catalogoDialog.esProveedor = esProveedor
        catalogoDialog.registro = registro || ({})
        cnombre.text = registro ? registro.nombre : ""
        cdescripcion.text = registro && !esProveedor ? registro.descripcion : ""
        cruc.text = registro && esProveedor ? registro.ruc : ""
        ctelefono.text = registro && esProveedor ? registro.telefono : ""
        ccorreo.text = registro && esProveedor ? registro.correo : ""
        cdireccion.text = registro && esProveedor ? registro.direccion : ""
        catalogoDialog.open()
    }
    component Titulo: Label { font.pixelSize: 28; font.bold: true; color: "#eef4ff" }
    component Subtitulo: Label { color: root.suave; font.pixelSize: 13; wrapMode: Text.WordWrap }
    component Tarjeta: Rectangle {
        id: tarjeta
        property string nombre: ""
        property string valor: "0"
        property string detalle: ""
        Layout.fillWidth: true; implicitHeight: 124
        color: root.panel; radius: 10; border.color: root.borde
        ColumnLayout {
            anchors.fill: parent; anchors.margins: 16; spacing: 5
            Subtitulo { text: tarjeta.nombre; Layout.fillWidth: true }
            Label { text: tarjeta.valor; font.pixelSize: 32; font.bold: true; color: "#e7f1ff" }
            Subtitulo { text: tarjeta.detalle; Layout.fillWidth: true }
        }
    }
    component CatalogPage: ColumnLayout {
        id: cp
        property bool esProveedor: false
        spacing: 14
        RowLayout {
            Layout.fillWidth: true
            ColumnLayout {
                Layout.fillWidth: true
                Titulo { text: cp.esProveedor ? "Proveedores" : "Categorías" }
                Subtitulo { text: cp.esProveedor ? "Contactos comerciales del inventario." : "Clasificación de los productos."; Layout.fillWidth: true }
            }
            Button { text: cp.esProveedor ? "+ Proveedor" : "+ Categoría"; highlighted: true; onClicked: root.abrirCatalogo(cp.esProveedor, null) }
        }
        Rectangle {
            color: root.panel; border.color: root.borde; radius: 10
            Layout.fillWidth: true; Layout.fillHeight: true
            ListView {
                id: catalogList
                anchors.fill: parent; anchors.margins: 12; spacing: 6; clip: true
                model: cp.esProveedor ? root.inventory.proveedores : root.inventory.categorias
                ScrollBar.vertical: ScrollBar {}
                delegate: Rectangle {
                    required property var modelData
                    width: ListView.view.width; height: 70; radius: 6; color: "#1b293c"
                    RowLayout {
                        anchors.fill: parent; anchors.margins: 10
                        ColumnLayout {
                            Layout.fillWidth: true
                            Label { text: modelData.nombre; font.bold: true; Layout.fillWidth: true; elide: Text.ElideRight }
                            Subtitulo { text: cp.esProveedor ? "RUC: " + modelData.ruc + " · " + modelData.telefono : modelData.descripcion; Layout.fillWidth: true; elide: Text.ElideRight; wrapMode: Text.NoWrap }
                        }
                        Button { text: "Editar"; onClicked: root.abrirCatalogo(cp.esProveedor, modelData) }
                    }
                }
                Label { anchors.centerIn: parent; visible: catalogList.count === 0; text: "Todavía no hay registros."; color: root.suave }
            }
        }
    }
    RowLayout {
        anchors.fill: parent; spacing: 0
        Rectangle {
            color: "#111b2b"; Layout.preferredWidth: 206; Layout.fillHeight: true
            ColumnLayout {
                anchors.fill: parent; anchors.margins: 16; spacing: 9
                Label { text: "SIGCI"; font.pixelSize: 30; font.bold: true; color: "#70a9ff" }
                Subtitulo { text: "CONTROL DE INVENTARIO"; font.pixelSize: 10 }
                Item { Layout.preferredHeight: 18 }
                Repeater {
                    model: ["Resumen", "Productos", "Categorías", "Proveedores"]
                    delegate: Button {
                        required property int index
                        required property string modelData
                        text: modelData; Layout.fillWidth: true
                        highlighted: root.pagina === index
                        onClicked: { root.pagina = index; root.inventory.limpiarMensaje(); root.limpiarSeleccion() }
                    }
                }
                Item { Layout.fillHeight: true }
                Subtitulo { text: "SQLite · Almacenamiento local"; Layout.fillWidth: true }
                Subtitulo { text: "v0.3.0 · Tecnología de Objetos"; Layout.fillWidth: true }
            }
        }
        ColumnLayout {
            Layout.fillWidth: true; Layout.fillHeight: true
            Layout.margins: 22; spacing: 12
            StackLayout {
                Layout.fillWidth: true; Layout.fillHeight: true; currentIndex: root.pagina
                ColumnLayout {
                    spacing: 14
                    Titulo { text: "Resumen del inventario" }
                    Subtitulo { text: "Consulta el estado actual de las existencias almacenadas."; Layout.fillWidth: true }
                    GridLayout {
                        columns: 2; columnSpacing: 12; rowSpacing: 12; Layout.fillWidth: true
                        Tarjeta { nombre: "Productos activos"; valor: String(root.inventory.resumen.activos || 0); detalle: "Catálogo habilitado" }
                        Tarjeta { nombre: "Unidades disponibles"; valor: String(root.inventory.resumen.unidades || 0); detalle: "Stock de productos activos" }
                        Tarjeta { nombre: "Stock crítico"; valor: String(root.inventory.resumen.criticos || 0); detalle: "Stock igual o inferior al mínimo" }
                        Tarjeta { nombre: "Proveedores"; valor: String(root.inventory.resumen.proveedores || 0); detalle: "Contactos registrados" }
                    }
                    Rectangle {
                        Layout.fillWidth: true; implicitHeight: 135; radius: 10; color: root.panel; border.color: root.borde
                        ColumnLayout {
                            anchors.fill: parent; anchors.margins: 16
                            Label { text: "Comienza por tu catálogo"; font.pixelSize: 19; font.bold: true }
                            Subtitulo { text: "Registra categorías y proveedores antes de crear productos. Los movimientos de stock llegarán en la versión 0.4.0."; Layout.fillWidth: true }
                            Button { text: "Ir a productos"; highlighted: true; onClicked: root.pagina = 1 }
                        }
                    }
                    Item { Layout.fillHeight: true }
                }
                ColumnLayout {
                    spacing: 10
                    Titulo { text: "Productos" }
                    Subtitulo { text: "Administra el catálogo y consulta sus existencias."; Layout.fillWidth: true }
                    RowLayout {
                        Layout.fillWidth: true
                        TextField { placeholderText: "Buscar código o nombre…"; Layout.fillWidth: true; onTextChanged: { root.limpiarSeleccion(); root.inventory.buscar(text) } }
                        Button { text: "+ Producto"; highlighted: true; onClicked: root.abrirProducto(null) }
                        Button { text: "Editar"; enabled: root.fila >= 0; onClicked: root.abrirProducto(root.elegido) }
                        Button {
                            text: root.elegido.activo ? "Desactivar" : "Reactivar"; enabled: root.fila >= 0
                            onClicked: estadoDialog.open()
                        }
                    }
                    Rectangle {
                        Layout.fillWidth: true; Layout.fillHeight: true; radius: 8; color: root.panel; border.color: root.borde; clip: true
                        ColumnLayout {
                            anchors.fill: parent; anchors.margins: 8; spacing: 2
                            HorizontalHeaderView { syncView: tabla; Layout.fillWidth: true; clip: true }
                            TableView {
                                id: tabla
                                Layout.fillWidth: true; Layout.fillHeight: true; clip: true
                                model: root.inventory.productos
                                rowSpacing: 1; columnSpacing: 1
                                columnWidthProvider: function(c) { return [112,184,140,155,105,76,76,95][c] }
                                rowHeightProvider: function(r) { return 43 }
                                ScrollBar.vertical: ScrollBar {}
                                ScrollBar.horizontal: ScrollBar {}
                                delegate: Rectangle {
                                    required property int row
                                    required property int column
                                    required property var display
                                    implicitWidth: 100; implicitHeight: 43
                                    color: root.fila === row ? "#25486f" : row % 2 === 0 ? "#1b293c" : "#172335"
                                    Label { anchors.fill: parent; anchors.margins: 8; verticalAlignment: Text.AlignVCenter; text: String(display); elide: Text.ElideRight; color: "#e5ecf8" }
                                    TapHandler { onTapped: { root.fila = row; root.elegido = root.inventory.producto(row); root.inventory.limpiarMensaje() } }
                                }
                                Label { anchors.centerIn: parent; visible: tabla.rows === 0; text: "No se encontraron productos."; color: root.suave }
                            }
                        }
                    }
                    Subtitulo { text: "Selecciona una fila para editarla. El código y el stock no se modifican desde este formulario."; Layout.fillWidth: true }
                }
                CatalogPage { esProveedor: false }
                CatalogPage { esProveedor: true }
            }
            RowLayout {
                Layout.fillWidth: true
                Label { text: root.inventory.mensaje || "Base de datos local disponible"; color: root.inventory.mensaje ? "#ffb4a9" : root.suave; Layout.fillWidth: true; wrapMode: Text.WordWrap }
                Button { text: "Actualizar"; onClicked: { root.limpiarSeleccion(); root.inventory.recargar() } }
            }
        }
    }
    Dialog {
        id: aviso; parent: Overlay.overlay; anchors.centerIn: parent
        modal: true; title: "Completa los catálogos"; standardButtons: Dialog.Ok
        Label { text: "Registra al menos una categoría y un proveedor."; wrapMode: Text.WordWrap }
    }
    Dialog {
        id: estadoDialog; parent: Overlay.overlay; anchors.centerIn: parent
        modal: true; title: root.elegido.activo ? "Desactivar producto" : "Reactivar producto"
        standardButtons: Dialog.Ok | Dialog.Cancel
        Label { text: "¿Confirmar el cambio de estado?" }
        onAccepted: { if (root.inventory.cambiarActivo(root.elegido.id, !root.elegido.activo)) root.limpiarSeleccion() }
    }
    Dialog {
        id: productoDialog; parent: Overlay.overlay; anchors.centerIn: parent
        modal: true; width: Math.min(560, root.width - 40)
        property var registro: ({})
        title: registro.id ? "Editar producto" : "Nuevo producto"
        contentItem: ColumnLayout {
            spacing: 7
            Label { text: "Código (SKU)" }
            TextField { id: pcodigo; Layout.fillWidth: true; enabled: !productoDialog.registro.id; placeholderText: "PROD-001" }
            Label { text: "Nombre" }
            TextField { id: pnombre; Layout.fillWidth: true }
            Label { text: "Descripción" }
            TextField { id: pdescripcion; Layout.fillWidth: true }
            RowLayout {
                ColumnLayout {
                    Layout.fillWidth: true
                    Label { text: "Precio unitario (S/)" }
                    TextField { id: pprecio; Layout.fillWidth: true; placeholderText: "89.90" }
                }
                ColumnLayout {
                    Layout.fillWidth: true
                    Label { text: "Stock mínimo" }
                    TextField { id: pminimo; Layout.fillWidth: true; validator: IntValidator { bottom: 0; top: 2147483647 }
                        inputMethodHints: Qt.ImhDigitsOnly }
                }
            }
            Label { text: "Categoría" }
            ComboBox { id: pcat; Layout.fillWidth: true; model: root.inventory.categorias; textRole: "nombre"; valueRole: "id" }
            Label { text: "Proveedor" }
            ComboBox { id: pprov; Layout.fillWidth: true; model: root.inventory.proveedores; textRole: "nombre"; valueRole: "id" }
            Subtitulo { text: "Stock inicial: 0. El stock existente se conserva al editar."; Layout.fillWidth: true }
            Label { text: root.inventory.mensaje; visible: text.length > 0; color: "#ffb4a9"; wrapMode: Text.WordWrap; Layout.fillWidth: true }
            RowLayout {
                Layout.alignment: Qt.AlignRight
                Button { text: "Cancelar"; onClicked: productoDialog.close() }
                Button {
                    text: "Guardar"; highlighted: true
                    enabled: pminimo.acceptableInput && pminimo.text.length > 0 && pcat.currentIndex >= 0 && pprov.currentIndex >= 0
                    onClicked: {
                        if (root.inventory.guardarProducto(productoDialog.registro.id || 0, pcodigo.text, pnombre.text, pdescripcion.text, pprecio.text, Number(pminimo.text), pcat.currentValue, pprov.currentValue)) {
                            productoDialog.close(); root.limpiarSeleccion()
                        }
                    }
                }
            }
        }
    }
    Dialog {
        id: catalogoDialog; parent: Overlay.overlay; anchors.centerIn: parent
        modal: true; width: Math.min(520, root.width - 40)
        property bool esProveedor: false
        property var registro: ({})
        title: (registro.id ? "Editar " : "Nueva / nuevo ") + (esProveedor ? "proveedor" : "categoría")
        contentItem: ColumnLayout {
            spacing: 8
            Label { text: "Nombre" }
            TextField { id: cnombre; Layout.fillWidth: true }
            Label { text: "Descripción"; visible: !catalogoDialog.esProveedor }
            TextField { id: cdescripcion; visible: !catalogoDialog.esProveedor; Layout.fillWidth: true }
            Label { text: "RUC (11 dígitos)"; visible: catalogoDialog.esProveedor }
            TextField { id: cruc; visible: catalogoDialog.esProveedor; Layout.fillWidth: true; maximumLength: 11 }
            Label { text: "Teléfono"; visible: catalogoDialog.esProveedor }
            TextField { id: ctelefono; visible: catalogoDialog.esProveedor; Layout.fillWidth: true }
            Label { text: "Correo"; visible: catalogoDialog.esProveedor }
            TextField { id: ccorreo; visible: catalogoDialog.esProveedor; Layout.fillWidth: true }
            Label { text: "Dirección"; visible: catalogoDialog.esProveedor }
            TextField { id: cdireccion; visible: catalogoDialog.esProveedor; Layout.fillWidth: true }
            Label { text: root.inventory.mensaje; visible: text.length > 0; color: "#ffb4a9"; wrapMode: Text.WordWrap; Layout.fillWidth: true }
            RowLayout {
                Layout.alignment: Qt.AlignRight
                Button { text: "Cancelar"; onClicked: catalogoDialog.close() }
                Button { text: "Guardar"; highlighted: true; onClicked: {
                    let ok = catalogoDialog.esProveedor
                        ? root.inventory.guardarProveedor(catalogoDialog.registro.id || 0, cnombre.text, cruc.text, ctelefono.text, ccorreo.text, cdireccion.text)
                        : root.inventory.guardarCategoria(catalogoDialog.registro.id || 0, cnombre.text, cdescripcion.text)
                    if (ok) { catalogoDialog.close(); root.limpiarSeleccion() }
                } }
            }
        }
    }
}
