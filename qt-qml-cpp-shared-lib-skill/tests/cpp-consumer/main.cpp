#include <MyQmlLib/MyService.h>
#include <QCoreApplication>
#include <QString>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    MyService service;
    const QString output = service.process(QStringLiteral("hello"));
    Q_UNUSED(output);

    return 0;
}
