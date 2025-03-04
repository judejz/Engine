#include "velocity_tracker.h"
#include "events.h"

namespace keels {

std::shared_ptr<PointerDownEvent> MockPointerDownEvent(Duration timeStamp, int64_t pointer, Offset position) {
    return std::make_shared<PointerDownEvent>(
        /* int64_t viewId */ 0,
        /* int64_t embedderId */ 0,
        /* Duration timeStamp */ timeStamp,
        /* int64_t pointer */ pointer,
        /* PointerDeviceKind kind */ PointerDeviceKind::TOUCH,
        /* int64_t device */ 0,
        /* Offset position */ position,
        /* int64_t buttons */ kPrimaryButton,
        /* bool obscured */ false,
        /* double pressure */ 1.0,
        /* double pressureMin */ 1.0,
        /* double pressureMax */ 1.0,
        /* double distanceMax */ 0.0,
        /* double size */ 0.0,
        /* double radiusMajor */ 0.0,
        /* double radiusMinor */ 0.0,
        /* double radiusMin */ 0.0,
        /* double radiusMax */ 0.0,
        /* double orientation */ 0.0,
        /* double tilt */ 0.0
    );
}

std::shared_ptr<PointerMoveEvent> MockPointerMoveEvent(Duration timeStamp, int64_t pointer, Offset position) {
    return std::make_shared<PointerMoveEvent>(
        /* int64_t viewId */ 0,
        /* int64_t embedderId */ 0,
        /* Duration timeStamp */ timeStamp,
        /* int64_t pointer */ pointer,
        /* PointerDeviceKind kind */ PointerDeviceKind::TOUCH,
        /* int64_t device */ 0,
        /* Offset position */ position,
        /* Offset delta */ Offset::zero,
        /* int64_t buttons */ kPrimaryButton,
        /* bool obscured */ false,
        /* double pressure */ 1.0,
        /* double pressureMin */ 1.0,
        /* double pressureMax */ 1.0,
        /* double distanceMax */ 0.0,
        /* double size */ 0.0,
        /* double radiusMajor */ 0.0,
        /* double radiusMinor */ 0.0,
        /* double radiusMin */ 0.0,
        /* double radiusMax */ 0.0,
        /* double orientation */ 0.0,
        /* double tilt */ 0.0,
        /* int64_t platformData */ 0,
        /* bool synthesized */ false
    );
}

std::shared_ptr<PointerUpEvent> MockPointerUpEvent(Duration timeStamp, int64_t pointer, Offset position) {
    return std::make_shared<PointerUpEvent>(
        /* int64_t viewId */ 0,
        /* int64_t embedderId */ 0,
        /* Duration timeStamp */ timeStamp,
        /* int64_t pointer */ pointer,
        /* PointerDeviceKind kind */ PointerDeviceKind::TOUCH,
        /* int64_t device */ 0,
        /* Offset position */ position,
        /* int64_t buttons */ 0,
        /* bool obscured */ false,
        /* double pressure */ 1.0,
        /* double pressureMin */ 1.0,
        /* double pressureMax */ 1.0,
        /* distanceMax */ 0.0,
        /* double distanceMax */ 0.0,
        /* double size */ 0.0,
        /* double radiusMajor */ 0.0,
        /* double radiusMinor */ 0.0,
        /* double radiusMin */ 0.0,
        /* double radiusMax */ 0.0,
        /* double orientation */ 0.0,
        /* double tilt */ 0.0
    );
}

const std::vector<std::shared_ptr<PointerEvent>> velocityEventData = {
    MockPointerDownEvent(
        Duration(216690896000),
        1,
        Offset(270.0, 538.2857055664062)
    ),
    MockPointerMoveEvent(
        Duration(216690906000),
        1,
        Offset(270.0, 538.2857055664062)
    ),
    MockPointerMoveEvent(
        Duration(216690951000),
        1,
        Offset(270.0, 530.8571166992188)
    ),
    MockPointerMoveEvent(
        Duration(216690959000),
        1,
        Offset(270.0, 526.8571166992188)
    ),
    MockPointerMoveEvent(
        Duration(216690967000),
        1,
        Offset(270.0, 521.4285888671875)
    ),
    MockPointerMoveEvent(
        Duration(216690975000),
        1,
        Offset(270.0, 515.4285888671875)
    ),
    MockPointerMoveEvent(
        Duration(216690983000),
        1,
        Offset(270.0, 506.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216690991000),
        1,
        Offset(268.8571472167969, 496.0)
    ),
    MockPointerMoveEvent(
        Duration(216690998000),
        1,
        Offset(267.4285583496094, 483.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216691006000),
        1,
        Offset(266.28570556640625, 469.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216691014000),
        1,
        Offset(265.4285583496094, 456.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216691021000),
        1,
        Offset(264.28570556640625, 443.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216691029000),
        1,
        Offset(264.0, 431.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216691036000),
        1,
        Offset(263.4285583496094, 421.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216691044000),
        1,
        Offset(263.4285583496094, 412.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216691052000),
        1,
        Offset(263.4285583496094, 404.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216691060000),
        1,
        Offset(263.4285583496094, 396.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216691068000),
        1,
        Offset(264.5714416503906, 390.0)
    ),
    MockPointerMoveEvent(
        Duration(216691075000),
        1,
        Offset(265.1428527832031, 384.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216691083000),
        1,
        Offset(266.0, 380.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216691091000),
        1,
        Offset(266.5714416503906, 376.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216691098000),
        1,
        Offset(267.1428527832031, 373.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216691106000),
        1,
        Offset(267.71429443359375, 370.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216691114000),
        1,
        Offset(268.28570556640625, 367.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216691121000),
        1,
        Offset(268.5714416503906, 366.0)
    ),
    MockPointerMoveEvent(
        Duration(216691130000),
        1,
        Offset(268.8571472167969, 364.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216691137000),
        1,
        Offset(269.1428527832031, 363.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216691145000),
        1,
        Offset(269.1428527832031, 362.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216691153000),
        1,
        Offset(269.4285583496094, 362.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216691168000),
        1,
        Offset(268.5714416503906, 365.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216691176000),
        1,
        Offset(267.1428527832031, 370.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216691183000),
        1,
        Offset(265.4285583496094, 376.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216691191000),
        1,
        Offset(263.1428527832031, 385.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216691199000),
        1,
        Offset(261.4285583496094, 396.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216691207000),
        1,
        Offset(259.71429443359375, 408.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216691215000),
        1,
        Offset(258.28570556640625, 419.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216691222000),
        1,
        Offset(257.4285583496094, 428.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216691230000),
        1,
        Offset(256.28570556640625, 436.0)
    ),
    MockPointerMoveEvent(
        Duration(216691238000),
        1,
        Offset(255.7142791748047, 442.0)
    ),
    MockPointerMoveEvent(
        Duration(216691245000),
        1,
        Offset(255.14285278320312, 447.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216691253000),
        1,
        Offset(254.85714721679688, 453.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216691261000),
        1,
        Offset(254.57142639160156, 458.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216691268000),
        1,
        Offset(254.2857208251953, 463.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216691276000),
        1,
        Offset(254.2857208251953, 470.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216691284000),
        1,
        Offset(254.2857208251953, 477.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216691292000),
        1,
        Offset(255.7142791748047, 487.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216691300000),
        1,
        Offset(256.8571472167969, 498.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216691307000),
        1,
        Offset(258.28570556640625, 507.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216691315000),
        1,
        Offset(259.4285583496094, 516.0)
    ),
    MockPointerMoveEvent(
        Duration(216691323000),
        1,
        Offset(260.28570556640625, 521.7142944335938)
    ),
    MockPointerUpEvent(
        Duration(216691338000),
        1,
        Offset(260.28570556640625, 521.7142944335938)
    ),
    MockPointerDownEvent(
        Duration(216691573000),
        2,
        Offset(266.0, 327.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216691588000),
        2,
        Offset(266.0, 327.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216691626000),
        2,
        Offset(261.1428527832031, 337.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216691634000),
        2,
        Offset(258.28570556640625, 343.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216691642000),
        2,
        Offset(254.57142639160156, 354.0)
    ),
    MockPointerMoveEvent(
        Duration(216691650000),
        2,
        Offset(250.2857208251953, 368.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216691657000),
        2,
        Offset(247.42857360839844, 382.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216691665000),
        2,
        Offset(245.14285278320312, 397.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216691673000),
        2,
        Offset(243.14285278320312, 411.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216691680000),
        2,
        Offset(242.2857208251953, 426.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216691688000),
        2,
        Offset(241.7142791748047, 440.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216691696000),
        2,
        Offset(241.7142791748047, 454.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216691703000),
        2,
        Offset(242.57142639160156, 467.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216691712000),
        2,
        Offset(243.42857360839844, 477.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216691720000),
        2,
        Offset(244.85714721679688, 485.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216691727000),
        2,
        Offset(246.2857208251953, 493.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216691735000),
        2,
        Offset(248.0, 499.71429443359375)
    ),
    MockPointerUpEvent(
        Duration(216691750000),
        2,
        Offset(248.0, 499.71429443359375)
    ),
    MockPointerDownEvent(
        Duration(216692255000),
        3,
        Offset(249.42857360839844, 351.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216692270000),
        3,
        Offset(249.42857360839844, 351.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216692309000),
        3,
        Offset(246.2857208251953, 361.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216692317000),
        3,
        Offset(244.0, 368.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216692325000),
        3,
        Offset(241.42857360839844, 377.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216692333000),
        3,
        Offset(237.7142791748047, 391.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216692340000),
        3,
        Offset(235.14285278320312, 406.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216692348000),
        3,
        Offset(232.57142639160156, 421.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216692356000),
        3,
        Offset(230.2857208251953, 436.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216692363000),
        3,
        Offset(228.2857208251953, 451.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216692371000),
        3,
        Offset(227.42857360839844, 466.0)
    ),
    MockPointerMoveEvent(
        Duration(216692378000),
        3,
        Offset(226.2857208251953, 479.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216692387000),
        3,
        Offset(225.7142791748047, 491.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216692395000),
        3,
        Offset(225.14285278320312, 501.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216692402000),
        3,
        Offset(224.85714721679688, 509.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216692410000),
        3,
        Offset(224.57142639160156, 514.8571166992188)
    ),
    MockPointerMoveEvent(
        Duration(216692418000),
        3,
        Offset(224.2857208251953, 519.4285888671875)
    ),
    MockPointerMoveEvent(
        Duration(216692425000),
        3,
        Offset(224.0, 523.4285888671875)
    ),
    MockPointerMoveEvent(
        Duration(216692433000),
        3,
        Offset(224.0, 527.1428833007812)
    ),
    MockPointerMoveEvent(
        Duration(216692441000),
        3,
        Offset(224.0, 530.5714111328125)
    ),
    MockPointerMoveEvent(
        Duration(216692448000),
        3,
        Offset(224.0, 533.1428833007812)
    ),
    MockPointerMoveEvent(
        Duration(216692456000),
        3,
        Offset(224.0, 535.4285888671875)
    ),
    MockPointerMoveEvent(
        Duration(216692464000),
        3,
        Offset(223.7142791748047, 536.8571166992188)
    ),
    MockPointerMoveEvent(
        Duration(216692472000),
        3,
        Offset(223.7142791748047, 538.2857055664062)
    ),
    MockPointerUpEvent(
        Duration(216692487000),
        3,
        Offset(223.7142791748047, 538.2857055664062)
    ),
    MockPointerDownEvent(
        Duration(216692678000),
        4,
        Offset(221.42857360839844, 526.2857055664062)
    ),
    MockPointerMoveEvent(
        Duration(216692701000),
        4,
        Offset(220.57142639160156, 514.8571166992188)
    ),
    MockPointerMoveEvent(
        Duration(216692708000),
        4,
        Offset(220.2857208251953, 508.0)
    ),
    MockPointerMoveEvent(
        Duration(216692716000),
        4,
        Offset(220.2857208251953, 498.0)
    ),
    MockPointerMoveEvent(
        Duration(216692724000),
        4,
        Offset(221.14285278320312, 484.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216692732000),
        4,
        Offset(221.7142791748047, 469.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216692740000),
        4,
        Offset(223.42857360839844, 453.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216692748000),
        4,
        Offset(225.7142791748047, 436.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216692755000),
        4,
        Offset(229.14285278320312, 418.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216692763000),
        4,
        Offset(232.85714721679688, 400.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216692770000),
        4,
        Offset(236.85714721679688, 382.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216692778000),
        4,
        Offset(241.14285278320312, 366.0)
    ),
    MockPointerMoveEvent(
        Duration(216692786000),
        4,
        Offset(244.85714721679688, 350.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216692793000),
        4,
        Offset(249.14285278320312, 335.4285583496094)
    ),
    MockPointerUpEvent(
        Duration(216692809000),
        4,
        Offset(249.14285278320312, 335.4285583496094)
    ),
    MockPointerDownEvent(
        Duration(216693222000),
        5,
        Offset(224.0, 545.4285888671875)
    ),
    MockPointerMoveEvent(
        Duration(216693245000),
        5,
        Offset(224.0, 545.4285888671875)
    ),
    MockPointerMoveEvent(
        Duration(216693275000),
        5,
        Offset(222.85714721679688, 535.1428833007812)
    ),
    MockPointerMoveEvent(
        Duration(216693284000),
        5,
        Offset(222.85714721679688, 528.8571166992188)
    ),
    MockPointerMoveEvent(
        Duration(216693291000),
        5,
        Offset(222.2857208251953, 518.5714111328125)
    ),
    MockPointerMoveEvent(
        Duration(216693299000),
        5,
        Offset(222.0, 503.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216693307000),
        5,
        Offset(222.0, 485.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216693314000),
        5,
        Offset(221.7142791748047, 464.0)
    ),
    MockPointerMoveEvent(
        Duration(216693322000),
        5,
        Offset(222.2857208251953, 440.28570556640625)
    ),
    MockPointerUpEvent(
        Duration(216693337000),
        5,
        Offset(222.2857208251953, 440.28570556640625)
    ),
    MockPointerDownEvent(
        Duration(216693985000),
        6,
        Offset(208.0, 544.0)
    ),
    MockPointerMoveEvent(
        Duration(216694047000),
        6,
        Offset(208.57142639160156, 532.2857055664062)
    ),
    MockPointerMoveEvent(
        Duration(216694054000),
        6,
        Offset(208.85714721679688, 525.7142944335938)
    ),
    MockPointerMoveEvent(
        Duration(216694062000),
        6,
        Offset(208.85714721679688, 515.1428833007812)
    ),
    MockPointerMoveEvent(
        Duration(216694070000),
        6,
        Offset(208.0, 501.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216694077000),
        6,
        Offset(207.42857360839844, 487.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216694085000),
        6,
        Offset(206.57142639160156, 472.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216694092000),
        6,
        Offset(206.57142639160156, 458.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216694100000),
        6,
        Offset(206.57142639160156, 446.0)
    ),
    MockPointerMoveEvent(
        Duration(216694108000),
        6,
        Offset(206.57142639160156, 434.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694116000),
        6,
        Offset(207.14285278320312, 423.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216694124000),
        6,
        Offset(208.57142639160156, 412.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216694131000),
        6,
        Offset(209.7142791748047, 402.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694139000),
        6,
        Offset(211.7142791748047, 393.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216694147000),
        6,
        Offset(213.42857360839844, 385.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216694154000),
        6,
        Offset(215.42857360839844, 378.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694162000),
        6,
        Offset(217.42857360839844, 371.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216694169000),
        6,
        Offset(219.42857360839844, 366.0)
    ),
    MockPointerMoveEvent(
        Duration(216694177000),
        6,
        Offset(221.42857360839844, 360.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216694185000),
        6,
        Offset(223.42857360839844, 356.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216694193000),
        6,
        Offset(225.14285278320312, 352.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694201000),
        6,
        Offset(226.85714721679688, 348.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216694209000),
        6,
        Offset(228.2857208251953, 346.0)
    ),
    MockPointerMoveEvent(
        Duration(216694216000),
        6,
        Offset(229.14285278320312, 343.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216694224000),
        6,
        Offset(230.0, 342.0)
    ),
    MockPointerMoveEvent(
        Duration(216694232000),
        6,
        Offset(230.57142639160156, 340.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216694239000),
        6,
        Offset(230.85714721679688, 339.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216694247000),
        6,
        Offset(230.85714721679688, 339.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216694262000),
        6,
        Offset(230.2857208251953, 342.0)
    ),
    MockPointerMoveEvent(
        Duration(216694270000),
        6,
        Offset(228.85714721679688, 346.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694278000),
        6,
        Offset(227.14285278320312, 352.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216694286000),
        6,
        Offset(225.42857360839844, 359.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216694294000),
        6,
        Offset(223.7142791748047, 367.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216694301000),
        6,
        Offset(222.57142639160156, 376.0)
    ),
    MockPointerMoveEvent(
        Duration(216694309000),
        6,
        Offset(221.42857360839844, 384.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694317000),
        6,
        Offset(220.85714721679688, 392.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694324000),
        6,
        Offset(220.0, 400.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216694332000),
        6,
        Offset(219.14285278320312, 409.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216694339000),
        6,
        Offset(218.85714721679688, 419.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216694348000),
        6,
        Offset(218.2857208251953, 428.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216694356000),
        6,
        Offset(218.2857208251953, 438.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216694363000),
        6,
        Offset(218.2857208251953, 447.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216694371000),
        6,
        Offset(218.2857208251953, 455.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216694379000),
        6,
        Offset(219.14285278320312, 462.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216694386000),
        6,
        Offset(220.0, 469.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216694394000),
        6,
        Offset(221.14285278320312, 475.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216694401000),
        6,
        Offset(222.0, 480.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216694409000),
        6,
        Offset(222.85714721679688, 485.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216694417000),
        6,
        Offset(224.0, 489.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216694425000),
        6,
        Offset(224.85714721679688, 492.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216694433000),
        6,
        Offset(225.42857360839844, 495.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216694440000),
        6,
        Offset(226.0, 497.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216694448000),
        6,
        Offset(226.2857208251953, 498.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694456000),
        6,
        Offset(226.2857208251953, 498.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216694471000),
        6,
        Offset(226.2857208251953, 498.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694479000),
        6,
        Offset(226.2857208251953, 496.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216694486000),
        6,
        Offset(226.2857208251953, 493.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216694494000),
        6,
        Offset(226.2857208251953, 490.0)
    ),
    MockPointerMoveEvent(
        Duration(216694502000),
        6,
        Offset(226.2857208251953, 486.0)
    ),
    MockPointerMoveEvent(
        Duration(216694510000),
        6,
        Offset(226.2857208251953, 480.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216694518000),
        6,
        Offset(226.2857208251953, 475.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216694525000),
        6,
        Offset(226.2857208251953, 468.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216694533000),
        6,
        Offset(226.2857208251953, 461.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216694541000),
        6,
        Offset(226.2857208251953, 452.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216694548000),
        6,
        Offset(226.57142639160156, 442.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694556000),
        6,
        Offset(226.57142639160156, 432.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694564000),
        6,
        Offset(226.85714721679688, 423.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216694571000),
        6,
        Offset(227.42857360839844, 416.0)
    ),
    MockPointerMoveEvent(
        Duration(216694580000),
        6,
        Offset(227.7142791748047, 410.0)
    ),
    MockPointerMoveEvent(
        Duration(216694587000),
        6,
        Offset(228.2857208251953, 404.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694595000),
        6,
        Offset(228.85714721679688, 399.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216694603000),
        6,
        Offset(229.14285278320312, 395.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216694610000),
        6,
        Offset(229.42857360839844, 392.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694618000),
        6,
        Offset(229.7142791748047, 390.0)
    ),
    MockPointerMoveEvent(
        Duration(216694625000),
        6,
        Offset(229.7142791748047, 388.0)
    ),
    MockPointerMoveEvent(
        Duration(216694633000),
        6,
        Offset(229.7142791748047, 386.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216694641000),
        6,
        Offset(229.7142791748047, 386.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694648000),
        6,
        Offset(229.7142791748047, 386.0)
    ),
    MockPointerMoveEvent(
        Duration(216694657000),
        6,
        Offset(228.85714721679688, 386.0)
    ),
    MockPointerMoveEvent(
        Duration(216694665000),
        6,
        Offset(228.0, 388.0)
    ),
    MockPointerMoveEvent(
        Duration(216694672000),
        6,
        Offset(226.0, 392.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216694680000),
        6,
        Offset(224.0, 397.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216694688000),
        6,
        Offset(222.0, 404.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694695000),
        6,
        Offset(219.7142791748047, 411.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216694703000),
        6,
        Offset(218.2857208251953, 418.0)
    ),
    MockPointerMoveEvent(
        Duration(216694710000),
        6,
        Offset(217.14285278320312, 425.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216694718000),
        6,
        Offset(215.7142791748047, 433.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216694726000),
        6,
        Offset(214.85714721679688, 442.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216694734000),
        6,
        Offset(214.0, 454.0)
    ),
    MockPointerMoveEvent(
        Duration(216694742000),
        6,
        Offset(214.0, 469.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216694749000),
        6,
        Offset(215.42857360839844, 485.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216694757000),
        6,
        Offset(217.7142791748047, 502.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216694765000),
        6,
        Offset(221.14285278320312, 521.4285888671875)
    ),
    MockPointerMoveEvent(
        Duration(216694772000),
        6,
        Offset(224.57142639160156, 541.1428833007812)
    ),
    MockPointerMoveEvent(
        Duration(216694780000),
        6,
        Offset(229.14285278320312, 561.1428833007812)
    ),
    MockPointerMoveEvent(
        Duration(216694788000),
        6,
        Offset(233.42857360839844, 578.8571166992188)
    ),
    MockPointerUpEvent(
        Duration(216694802000),
        6,
        Offset(233.42857360839844, 578.8571166992188)
    ),
    MockPointerDownEvent(
        Duration(216695344000),
        7,
        Offset(253.42857360839844, 310.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216695352000),
        7,
        Offset(253.42857360839844, 310.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216695359000),
        7,
        Offset(252.85714721679688, 318.0)
    ),
    MockPointerMoveEvent(
        Duration(216695367000),
        7,
        Offset(251.14285278320312, 322.0)
    ),
    MockPointerMoveEvent(
        Duration(216695375000),
        7,
        Offset(248.85714721679688, 327.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216695382000),
        7,
        Offset(246.0, 334.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216695390000),
        7,
        Offset(242.57142639160156, 344.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216695397000),
        7,
        Offset(238.85714721679688, 357.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216695406000),
        7,
        Offset(235.7142791748047, 371.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216695414000),
        7,
        Offset(232.2857208251953, 386.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216695421000),
        7,
        Offset(229.42857360839844, 402.0)
    ),
    MockPointerMoveEvent(
        Duration(216695429000),
        7,
        Offset(227.42857360839844, 416.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216695437000),
        7,
        Offset(226.2857208251953, 431.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216695444000),
        7,
        Offset(226.2857208251953, 446.0)
    ),
    MockPointerMoveEvent(
        Duration(216695452000),
        7,
        Offset(227.7142791748047, 460.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216695459000),
        7,
        Offset(230.0, 475.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216695467000),
        7,
        Offset(232.2857208251953, 489.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216695475000),
        7,
        Offset(235.7142791748047, 504.0)
    ),
    MockPointerUpEvent(
        Duration(216695490000),
        7,
        Offset(235.7142791748047, 504.0)
    ),
    MockPointerDownEvent(
        Duration(216695885000),
        8,
        Offset(238.85714721679688, 524.0)
    ),
    MockPointerMoveEvent(
        Duration(216695908000),
        8,
        Offset(236.2857208251953, 515.7142944335938)
    ),
    MockPointerMoveEvent(
        Duration(216695916000),
        8,
        Offset(234.85714721679688, 509.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216695924000),
        8,
        Offset(232.57142639160156, 498.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216695931000),
        8,
        Offset(230.57142639160156, 483.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216695939000),
        8,
        Offset(229.14285278320312, 466.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216695947000),
        8,
        Offset(229.14285278320312, 446.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216695955000),
        8,
        Offset(230.57142639160156, 424.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216695963000),
        8,
        Offset(232.57142639160156, 402.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216695970000),
        8,
        Offset(235.14285278320312, 380.0)
    ),
    MockPointerMoveEvent(
        Duration(216695978000),
        8,
        Offset(238.57142639160156, 359.4285583496094)
    ),
    MockPointerUpEvent(
        Duration(216695993000),
        8,
        Offset(238.57142639160156, 359.4285583496094)
    ),
    MockPointerDownEvent(
        Duration(216696429000),
        9,
        Offset(238.2857208251953, 568.5714111328125)
    ),
    MockPointerMoveEvent(
        Duration(216696459000),
        9,
        Offset(234.0, 560.0)
    ),
    MockPointerMoveEvent(
        Duration(216696467000),
        9,
        Offset(231.42857360839844, 553.1428833007812)
    ),
    MockPointerMoveEvent(
        Duration(216696475000),
        9,
        Offset(228.2857208251953, 543.1428833007812)
    ),
    MockPointerMoveEvent(
        Duration(216696483000),
        9,
        Offset(225.42857360839844, 528.8571166992188)
    ),
    MockPointerMoveEvent(
        Duration(216696491000),
        9,
        Offset(223.14285278320312, 512.2857055664062)
    ),
    MockPointerMoveEvent(
        Duration(216696498000),
        9,
        Offset(222.0, 495.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216696506000),
        9,
        Offset(221.7142791748047, 477.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216696514000),
        9,
        Offset(221.7142791748047, 458.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216696521000),
        9,
        Offset(223.14285278320312, 438.0)
    ),
    MockPointerMoveEvent(
        Duration(216696529000),
        9,
        Offset(224.2857208251953, 416.28570556640625)
    ),
    MockPointerUpEvent(
        Duration(216696544000),
        9,
        Offset(224.2857208251953, 416.28570556640625)
    ),
    MockPointerDownEvent(
        Duration(216696974000),
        10,
        Offset(218.57142639160156, 530.5714111328125)
    ),
    MockPointerMoveEvent(
        Duration(216697012000),
        10,
        Offset(220.2857208251953, 522.0)
    ),
    MockPointerMoveEvent(
        Duration(216697020000),
        10,
        Offset(221.14285278320312, 517.7142944335938)
    ),
    MockPointerMoveEvent(
        Duration(216697028000),
        10,
        Offset(222.2857208251953, 511.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216697036000),
        10,
        Offset(224.0, 504.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216697044000),
        10,
        Offset(227.14285278320312, 490.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216697052000),
        10,
        Offset(229.42857360839844, 474.0)
    ),
    MockPointerMoveEvent(
        Duration(216697059000),
        10,
        Offset(231.42857360839844, 454.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216697067000),
        10,
        Offset(233.7142791748047, 431.1428527832031)
    ),
    MockPointerUpEvent(
        Duration(216697082000),
        10,
        Offset(233.7142791748047, 431.1428527832031)
    ),
    MockPointerDownEvent(
        Duration(216697435000),
        11,
        Offset(257.1428527832031, 285.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216697465000),
        11,
        Offset(251.7142791748047, 296.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216697473000),
        11,
        Offset(248.2857208251953, 304.0)
    ),
    MockPointerMoveEvent(
        Duration(216697481000),
        11,
        Offset(244.57142639160156, 314.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216697489000),
        11,
        Offset(240.2857208251953, 329.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216697497000),
        11,
        Offset(236.85714721679688, 345.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216697505000),
        11,
        Offset(233.7142791748047, 361.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216697512000),
        11,
        Offset(231.14285278320312, 378.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216697520000),
        11,
        Offset(229.42857360839844, 395.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216697528000),
        11,
        Offset(229.42857360839844, 412.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216697535000),
        11,
        Offset(230.85714721679688, 430.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216697543000),
        11,
        Offset(233.42857360839844, 449.71429443359375)
    ),
    MockPointerUpEvent(
        Duration(216697558000),
        11,
        Offset(233.42857360839844, 449.71429443359375)
    ),
    MockPointerDownEvent(
        Duration(216697749000),
        12,
        Offset(246.0, 311.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216697780000),
        12,
        Offset(244.57142639160156, 318.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216697787000),
        12,
        Offset(243.14285278320312, 325.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216697795000),
        12,
        Offset(241.42857360839844, 336.0)
    ),
    MockPointerMoveEvent(
        Duration(216697803000),
        12,
        Offset(239.7142791748047, 351.1428527832031)
    ),
    MockPointerMoveEvent(
        Duration(216697811000),
        12,
        Offset(238.2857208251953, 368.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216697819000),
        12,
        Offset(238.0, 389.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216697826000),
        12,
        Offset(239.14285278320312, 412.0)
    ),
    MockPointerMoveEvent(
        Duration(216697834000),
        12,
        Offset(242.2857208251953, 438.0)
    ),
    MockPointerMoveEvent(
        Duration(216697842000),
        12,
        Offset(247.42857360839844, 466.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216697849000),
        12,
        Offset(254.2857208251953, 497.71429443359375)
    ),
    MockPointerUpEvent(
        Duration(216697864000),
        12,
        Offset(254.2857208251953, 497.71429443359375)
    ),
    MockPointerDownEvent(
        Duration(216698321000),
        13,
        Offset(250.0, 306.0)
    ),
    MockPointerMoveEvent(
        Duration(216698328000),
        13,
        Offset(250.0, 306.0)
    ),
    MockPointerMoveEvent(
        Duration(216698344000),
        13,
        Offset(249.14285278320312, 314.0)
    ),
    MockPointerMoveEvent(
        Duration(216698351000),
        13,
        Offset(247.42857360839844, 319.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216698359000),
        13,
        Offset(245.14285278320312, 326.8571472167969)
    ),
    MockPointerMoveEvent(
        Duration(216698366000),
        13,
        Offset(241.7142791748047, 339.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216698374000),
        13,
        Offset(238.57142639160156, 355.71429443359375)
    ),
    MockPointerMoveEvent(
        Duration(216698382000),
        13,
        Offset(236.2857208251953, 374.28570556640625)
    ),
    MockPointerMoveEvent(
        Duration(216698390000),
        13,
        Offset(235.14285278320312, 396.5714416503906)
    ),
    MockPointerMoveEvent(
        Duration(216698398000),
        13,
        Offset(236.57142639160156, 421.4285583496094)
    ),
    MockPointerMoveEvent(
        Duration(216698406000),
        13,
        Offset(241.14285278320312, 451.4285583496094)
    ),
    MockPointerUpEvent(
        Duration(216698421000),
        13,
        Offset(241.14285278320312, 451.4285583496094)
    ),
};
const std::vector<std::shared_ptr<PointerEvent>> interruptedVelocityEventData = {
    MockPointerDownEvent(
      Duration(216698321000),
      13,
      Offset(250.0, 306.0)
    ),
  
    MockPointerMoveEvent(
      Duration(216698328000),
      13,
      Offset(250.0, 306.0)
    ),
    MockPointerMoveEvent(
      Duration(216698344000),
      13,
      Offset(249.14285278320312, 314.0)
    ),
    MockPointerMoveEvent(
      Duration(216698351000),
      13,
      Offset(247.42857360839844, 319.4285583496094)
    ),
    MockPointerMoveEvent(
      Duration(216698359000),
      13,
      Offset(245.14285278320312, 326.8571472167969)
    ),
    MockPointerMoveEvent(
      Duration(216698366000),
      13,
      Offset(241.7142791748047, 339.4285583496094)
    ),
  
    // The pointer "stops" here because we've introduced a 40+ms gap
    // in the move event stream. See kAssumePointerMoveStoppedMilliseconds
    // in velocity_tracker.dart.
  
    MockPointerMoveEvent(
      Duration(216698374000 + 40000),
      13,
      Offset(238.57142639160156, 355.71429443359375)
    ),
    MockPointerMoveEvent(
      Duration(216698382000 + 40000),
      13,
      Offset(236.2857208251953, 374.28570556640625)
    ),
    MockPointerMoveEvent(
      Duration(216698390000 + 40000),
      13,
      Offset(235.14285278320312, 396.5714416503906)
    ),
    MockPointerMoveEvent(
      Duration(216698398000 + 40000),
      13,
      Offset(236.57142639160156, 421.4285583496094)
    ),
    MockPointerMoveEvent(
      Duration(216698406000 + 40000),
      13,
      Offset(241.14285278320312, 451.4285583496094)
    ),
    MockPointerUpEvent(
      Duration(216698421000 + 40000),
      13,
      Offset(241.14285278320312, 451.4285583496094)
    ),
};

}  // namespace keels