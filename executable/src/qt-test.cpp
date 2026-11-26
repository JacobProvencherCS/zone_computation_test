#include <QGuiApplication>
#include <QColor>
#include <QPropertyAnimation>
#include <QVector3D>

#include <Qt3DCore/QEntity>
#include <Qt3DCore/QTransform>
#include <Qt3DRender/QCamera>
#include <Qt3DRender/QCameraLens>
#include <Qt3DRender/QPointLight>
#include <Qt3DExtras/Qt3DWindow>
#include <Qt3DExtras/QForwardRenderer>
#include <Qt3DExtras/QFirstPersonCameraController>
#include <Qt3DExtras/QPhongMaterial>
#include <Qt3DExtras/QCuboidMesh>

#include <memory>

// Crée un cube enfant de `parent` (Qt en devient propriétaire) et retourne son QTransform.
static Qt3DCore::QTransform *addCube(Qt3DCore::QEntity *parent,
                                     const QColor &color,
                                     const QVector3D &position)
{
    auto *entity = new Qt3DCore::QEntity(parent);
    auto *mesh = new Qt3DExtras::QCuboidMesh(entity);
    auto *material = new Qt3DExtras::QPhongMaterial(entity);
    auto *transform = new Qt3DCore::QTransform(entity);

    material->setDiffuse(color);
    transform->setTranslation(position);

    entity->addComponent(mesh);
    entity->addComponent(material);
    entity->addComponent(transform);
    return transform;
}

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    Qt3DExtras::Qt3DWindow view;
    view.defaultFrameGraph()->setClearColor(QColor(0x202020));

    // Racine de la scène : possédée par un unique_ptr.
    // Tous les enfants ont un parent Qt, donc ils sont détruits avec la racine.
    auto root = std::make_unique<Qt3DCore::QEntity>();

    // Caméra (possédée par la fenêtre)
    auto *camera = view.camera();
    camera->lens()->setPerspectiveProjection(60.0f, 16.0f / 9.0f, 0.1f, 1000.0f);
    camera->setPosition(QVector3D(0, 3, 25));
    camera->setViewCenter(QVector3D(0, 0, 0));
    camera->setUpVector(QVector3D(0, 1, 0));

    // Déplacement libre (parent = root)
    auto *controller = new Qt3DExtras::QFirstPersonCameraController(root.get());
    controller->setCamera(camera);
    controller->setLinearSpeed(20.0f);
    controller->setLookSpeed(180.0f);

    // Lumière
    auto *lightEntity = new Qt3DCore::QEntity(root.get());
    auto *light = new Qt3DRender::QPointLight(lightEntity);
    light->setIntensity(1.2f);
    auto *lightTransform = new Qt3DCore::QTransform(lightEntity);
    lightTransform->setTranslation(QVector3D(0, 30, 0));
    lightEntity->addComponent(light);
    lightEntity->addComponent(lightTransform);

    // Cube central rouge qui tourne
    auto *centerTransform = addCube(root.get(), Qt::red, QVector3D(0, 0, 0));

    // Animation sans parent Qt : possédée par un unique_ptr
    auto anim = std::make_unique<QPropertyAnimation>(centerTransform, "rotationY");
    anim->setStartValue(0);
    anim->setEndValue(360);
    anim->setDuration(4000);
    anim->setLoopCount(-1);
    anim->start();

    // Grille de cubes colorés
    for (int i = -5; i <= 5; ++i) {
        for (int j = -5; j <= 5; ++j) {
            if (i == 0 && j == 0) continue;
            addCube(root.get(),
                    QColor::fromHsv(((i + 5) * 25 + (j + 5) * 10) % 360, 200, 220),
                    QVector3D(i * 4.0f, 0, j * 4.0f));
        }
    }

    view.setRootEntity(root.get());
    view.resize(1280, 720);
    view.show();

    return app.exec();
}