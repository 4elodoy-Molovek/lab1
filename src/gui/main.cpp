#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QQuickStyle>
#include <QMessageBox>
#include <QString>
#include "AppController.h"

using namespace Qt::StringLiterals;

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Устанавливаем стиль
    QQuickStyle::setStyle("Material");

    // Регистрируем С++ контроллер
    qmlRegisterType<AppController>("Chislaki.App", 1, 0, "AppController");

    QQmlApplicationEngine engine;
    
    // Вручную загружаем главный файл интерфейса
    QQmlComponent component(&engine, u"qrc:/main.qml"_s);

    // Проверяем на ошибки компиляции QML (опечатки, пути)
    if (component.isError()) {
        QString errorText = "Ошибки парсинга QML:\n\n";
        for (const auto& err : component.errors()) {
            errorText += err.toString() + "\n";
        }
        // Выводим ошибку на экран в виде всплывающего окна
        QMessageBox::critical(nullptr, "Критическая ошибка QML", errorText);
        return -1;
    }

    // Пробуем создать само окно
    QObject *obj = component.create();
    if (!obj) {
        QString errorText = "Ошибки создания окна QML:\n\n";
        for (const auto& err : component.errors()) {
            errorText += err.toString() + "\n";
        }
        QMessageBox::critical(nullptr, "Критическая ошибка QML", errorText);
        return -1;
    }

    return app.exec();
}