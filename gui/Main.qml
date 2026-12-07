import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Controls.Basic as Basic
import QtQuick.Layouts
import QtQuick.Dialogs as Dialogs

ApplicationWindow {
    id: root
    required property var inventory
    width: 1280; height: 800
    minimumWidth: 1000; minimumHeight: 680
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
    function abrirMovimiento(p) {
        inventory.limpiarMensaje()
        if (!inventory.productosActivos.length) {
            sinActivos.open(); return
        }
        root.pagina = 4
        mproducto.currentIndex = p ? mproducto.indexOfValue(p.id) : 0
        if (mproducto.currentIndex < 0) mproducto.currentIndex = 0
        mtipo.currentIndex = 0
        mcantidad.text = "1"
        mobservacion.text = ""
        movimientoDialog.open()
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
                    model: ["Resumen", "Productos", "Categorías", "Proveedores", "Movimientos", "Alertas", "Reportes"]
                    delegate: Basic.Button {
                        id: navButton
                        required property int index
                        required property string modelData
                        text: modelData; Layout.fillWidth: true; implicitHeight: 44
                        contentItem: Label {
                            text: navButton.text; color: "#e5edfa"; verticalAlignment: Text.AlignVCenter
                            leftPadding: 12; font.pixelSize: 14
                        }
                        background: Rectangle {
                            radius: 7; color: root.pagina === navButton.index ? "#2563eb" : navButton.hovered ? "#253449" : "#172335"
                        }
                        highlighted: root.pagina === index
                        onClicked: { root.pagina = index; root.inventory.limpiarMensaje(); root.limpiarSeleccion() }
                    }
                }
                Item { Layout.fillHeight: true }
                Subtitulo { text: "SQLite · Almacenamiento local"; Layout.fillWidth: true }
                Subtitulo { text: "v1.0.0 · Tecnología de Objetos"; Layout.fillWidth: true }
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
                            Subtitulo { text: "Registra categorías y proveedores antes de crear productos. Luego registra las entradas y salidas desde Movimientos."; Layout.fillWidth: true }
                            RowLayout {
                                Button { text: "Ir a productos"; highlighted: true; onClicked: root.pagina = 1 }
                                Button { text: "Registrar movimiento"; onClicked: root.abrirMovimiento(null) }
                            }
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
                            text: root.fila < 0 || root.elegido.activo ? "Desactivar" : "Reactivar"; enabled: root.fila >= 0
                            onClicked: estadoDialog.open()
                        }
                    }
                    Rectangle {
                        Layout.fillWidth: true; Layout.fillHeight: true; radius: 8; color: root.panel; border.color: root.borde; clip: true
                        ColumnLayout {
                            anchors.fill: parent; anchors.margins: 8; spacing: 2
                            HorizontalHeaderView { syncView: tabla; Layout.fillWidth: true; clip: true }
                            Item {
                                Layout.fillWidth: true; Layout.fillHeight: true; clip: true
                                TableView {
                                id: tabla
                                anchors.fill: parent; clip: true
                                model: root.inventory.productos
                                rowSpacing: 1; columnSpacing: 1
                                columnWidthProvider: function(c) {
                                    return [112,184,140,155,105,76,76,95][c] * Math.max(1, (tabla.width - 7) / 943)
                                }
                                onWidthChanged: forceLayout()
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
                                }
                                Label { anchors.centerIn: parent; visible: tabla.rows === 0; text: "No se encontraron productos."; color: root.suave }
                            }
                        }
                    }
                    RowLayout {
                        Layout.fillWidth: true
                        Subtitulo { text: "Selecciona una fila para editarla. El stock se modifica mediante movimientos."; Layout.fillWidth: true }
                        Button { text: "Registrar movimiento"; enabled: root.fila >= 0 && !!root.elegido.activo; onClicked: root.abrirMovimiento(root.elegido) }
                    }
                }
                CatalogPage { esProveedor: false }
                CatalogPage { esProveedor: true }
                ColumnLayout {
                    spacing: 12
                    RowLayout {
                        Layout.fillWidth: true
                        ColumnLayout {
                            Layout.fillWidth: true
                            Titulo { text: "Movimientos de inventario" }
                            Subtitulo { text: "Entradas, salidas y ajustes con historial de existencias."; Layout.fillWidth: true }
                        }
                        Button { text: "+ Movimiento"; highlighted: true; onClicked: root.abrirMovimiento(null) }
                    }
                    Rectangle {
                        Layout.fillWidth: true; Layout.fillHeight: true; radius: 8
                        color: root.panel; border.color: root.borde
                        ColumnLayout {
                            anchors.fill: parent; anchors.margins: 12; spacing: 8
                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Historial"; font.bold: true; font.pixelSize: 18; Layout.fillWidth: true }
                                Subtitulo { text: String(root.inventory.movimientos.length) + " registros · UTC" }
                            }
                            ListView {
                                id: historial
                                Layout.fillWidth: true; Layout.fillHeight: true; clip: true; spacing: 7
                                model: root.inventory.movimientos
                                ScrollBar.vertical: ScrollBar {}
                                delegate: Rectangle {
                                    required property var modelData
                                    width: ListView.view.width; height: 106; radius: 7; color: "#1b293c"
                                    RowLayout {
                                        anchors.fill: parent; anchors.margins: 12; spacing: 12
                                        Rectangle {
                                            Layout.preferredWidth: 84; Layout.preferredHeight: 32; radius: 6
                                            color: modelData.tipo === "ENTRADA" ? "#14532d" : modelData.tipo === "SALIDA" ? "#7f1d1d" : "#58401a"
                                            Label { anchors.centerIn: parent; text: modelData.tipo; color: "white"; font.bold: true; font.pixelSize: 12 }
                                        }
                                        ColumnLayout {
                                            Layout.fillWidth: true
                                            Label { text: modelData.codigo + " · " + modelData.nombre; font.bold: true; Layout.fillWidth: true; elide: Text.ElideRight }
                                            Subtitulo { text: modelData.fecha.replace("T", " ").replace("Z", " UTC") + " · #" + modelData.id; Layout.fillWidth: true }
                                            Subtitulo { text: modelData.observacion || "Sin observación"; Layout.fillWidth: true; maximumLineCount: 2; elide: Text.ElideRight }
                                        }
                                        ColumnLayout {
                                            Layout.preferredWidth: 126
                                            Label { text: String(modelData.stock_anterior) + " → " + String(modelData.stock_final); font.bold: true; color: "#e7f1ff"; Layout.fillWidth: true; horizontalAlignment: Text.AlignRight; elide: Text.ElideRight }
                                            Subtitulo { text: modelData.tipo === "AJUSTE" ? "Stock objetivo" : "Cantidad: " + modelData.cantidad; Layout.alignment: Qt.AlignRight }
                                        }
                                    }
                                }
                            }
                            Subtitulo { text: "Todavía no hay movimientos. Registra una entrada para comenzar."; visible: historial.count === 0; Layout.fillWidth: true }
                        }
                    }
                    Subtitulo { text: "El stock y el historial se guardan juntos. Un ajuste establece el stock final y requiere una justificación."; Layout.fillWidth: true }
                }
                ColumnLayout {
                    spacing: 12
                    Titulo { text: "Alertas de stock" }
                    Subtitulo { text: "Productos activos con existencias iguales o inferiores al mínimo."; Layout.fillWidth: true }
                    Label { text: root.inventory.avisoStock; color: "#fbbf24"; visible: text.length > 0; Layout.fillWidth: true }
                    ListView {
                        id: alertList; Layout.fillWidth: true; Layout.fillHeight: true; clip: true; spacing: 8
                        model: root.inventory.alertas
                        ScrollBar.vertical: ScrollBar {}
                        delegate: Rectangle {
                            required property var modelData
                            width: ListView.view.width; height: 84; radius: 8; color: root.panel; border.color: root.borde
                            RowLayout {
                                anchors.fill: parent; anchors.margins: 12
                                ColumnLayout {
                                    Layout.fillWidth: true
                                    Label { text: modelData.codigo + " · " + modelData.nombre; font.bold: true; Layout.fillWidth: true; elide: Text.ElideRight }
                                    Subtitulo { text: "Stock: " + modelData.stock_actual + " / mínimo: " + modelData.stock_minimo + " · Reposición sugerida: " + (modelData.reposicionPosible ? modelData.reposicion : "revisar mínimo"); Layout.fillWidth: true }
                                }
                                Button { text: "Registrar entrada"; onClicked: root.abrirMovimiento(modelData) }
                            }
                        }
                        Label { anchors.centerIn: parent; text: "No hay productos críticos."; visible: alertList.count === 0; color: root.suave }
                    }
                    Subtitulo { text: "Sugerencia: superar el mínimo en una unidad. No sustituye una política de compras."; Layout.fillWidth: true }
                }
                ColumnLayout {
                    spacing: 14
                    Titulo { text: "Reportes e importación" }
                    Subtitulo { text: "Exporta el catálogo y los movimientos a CSV. Importa productos nuevos con stock cero."; Layout.fillWidth: true }
                    RowLayout {
                        Layout.fillWidth: true
                        Tarjeta { nombre: "Productos activos"; valor: String(root.inventory.resumen.activos || 0); detalle: "Catálogo" }
                        Tarjeta { nombre: "Movimientos"; valor: String(root.inventory.movimientos.length); detalle: "Historial" }
                    }
                    RowLayout {
                        Button { text: "Exportar productos"; enabled: !root.inventory.exportando; onClicked: { salidaCSV.historial = false; salidaCSV.open() } }
                        Button { text: "Exportar movimientos"; enabled: !root.inventory.exportando; onClicked: { salidaCSV.historial = true; salidaCSV.open() } }
                        Button { text: "Importar productos"; highlighted: true; onClicked: entradaCSV.open() }
                    }
                    RowLayout {
                        BusyIndicator { running: root.inventory.exportando; visible: running }
                        Subtitulo { text: root.inventory.exportando ? "Exportando en segundo plano…" : "Última exportación: " + root.inventory.exportacionMs + " ms" }
                    }
                    Subtitulo { text: "CSV de entrada (UTF-8, coma): codigo,nombre,descripcion,precio,stock_minimo,categoria_id,proveedor_id"; Layout.fillWidth: true }
                    Subtitulo { text: "Categorías (ID: nombre): " + root.inventory.categorias.map(c => c.id + ": " + c.nombre).join(" · "); Layout.fillWidth: true }
                    Subtitulo { text: "Proveedores (ID: nombre): " + root.inventory.proveedores.map(p => p.id + ": " + p.nombre).join(" · "); Layout.fillWidth: true }
                    Item { Layout.fillHeight: true }
                }
            }
            RowLayout {
                Layout.fillWidth: true
                Label { text: root.inventory.mensaje || "Base de datos local disponible"; color: root.inventory.mensaje ? "#ffb4a9" : root.suave; Layout.fillWidth: true; wrapMode: Text.WordWrap }
                Button { text: "Actualizar"; onClicked: { root.limpiarSeleccion(); root.inventory.recargar() } }
            }
        }
    }
    Dialogs.FileDialog {
        id: entradaCSV; title: "Importar productos"; nameFilters: ["CSV (*.csv)"]
        onAccepted: { root.limpiarSeleccion(); root.inventory.importarCSV(selectedFile) }
    }
    Dialogs.FileDialog {
        id: salidaCSV; title: "Guardar reporte CSV"; fileMode: Dialogs.FileDialog.SaveFile
        property bool historial: false
        nameFilters: ["CSV (*.csv)"]; defaultSuffix: "csv"
        onAccepted: root.inventory.exportarCSV(selectedFile, historial)
    }
    Dialog {
        id: sinActivos; parent: Overlay.overlay; anchors.centerIn: parent
        modal: true; title: "No hay productos activos"; standardButtons: Dialog.Ok
        Label { text: "Registra o reactiva un producto antes de registrar un movimiento."; wrapMode: Text.WordWrap; width: 360 }
    }
    Dialog {
        id: movimientoDialog; parent: Overlay.overlay; anchors.centerIn: parent
        modal: true; title: "Nuevo movimiento"; width: Math.min(540, root.width - 40)
        contentItem: ColumnLayout {
            spacing: 8
            Label { text: "Producto" }
            ComboBox { id: mproducto; Layout.fillWidth: true; model: root.inventory.productosActivos; textRole: "etiqueta"; valueRole: "id" }
            Subtitulo {
                text: mproducto.currentIndex >= 0 && mproducto.currentIndex < root.inventory.productosActivos.length
                    ? "Existencias actuales: " + root.inventory.productosActivos[mproducto.currentIndex].stock_actual : "Selecciona un producto"
                Layout.fillWidth: true
            }
            Label { text: "Tipo de movimiento" }
            ComboBox { id: mtipo; Layout.fillWidth: true; model: ["ENTRADA", "SALIDA", "AJUSTE"] }
            Label { text: mtipo.currentIndex === 2 ? "Stock final deseado" : "Cantidad de unidades" }
            TextField { id: mcantidad; Layout.fillWidth: true; validator: IntValidator { bottom: mtipo.currentIndex === 2 ? 0 : 1; top: 2147483647 }
                inputMethodHints: Qt.ImhDigitsOnly }
            Subtitulo { text: mtipo.currentIndex === 2 ? "El ajuste reemplaza el stock por esta cantidad; no es una diferencia." : "La cantidad debe ser mayor que cero."; Layout.fillWidth: true }
            Label { text: mtipo.currentIndex === 2 ? "Justificación (obligatoria)" : "Observación (opcional)" }
            TextField { id: mobservacion; Layout.fillWidth: true; maximumLength: 300 }
            Label { text: root.inventory.mensaje; visible: text.length > 0; color: "#ffb4a9"; wrapMode: Text.WordWrap; Layout.fillWidth: true }
            RowLayout {
                Layout.alignment: Qt.AlignRight
                Button { text: "Cancelar"; onClicked: movimientoDialog.close() }
                Button {
                    text: "Registrar"; highlighted: true
                    enabled: mproducto.currentIndex >= 0 && mcantidad.acceptableInput && mcantidad.text.length > 0 && (mtipo.currentIndex !== 2 || mobservacion.text.trim().length > 0)
                    onClicked: {
                        if (root.inventory.registrarMovimiento(mproducto.currentValue, mtipo.currentText, Number(mcantidad.text), mobservacion.text)) {
                            root.limpiarSeleccion(); movimientoDialog.close()
                        }
                    }
                }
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
