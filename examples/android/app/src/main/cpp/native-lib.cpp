#include "live_face_tracker/tracker.hpp"

#include <android/log.h>
#include <jni.h>
#include <opencv2/imgproc.hpp>

#include <memory>
#include <string>
#include <vector>

namespace {

std::string toString(JNIEnv* env, jstring value) {
    if (!value) {
        return {};
    }

    const char* chars = env->GetStringUTFChars(value, nullptr);
    std::string result(chars ? chars : "");
    env->ReleaseStringUTFChars(value, chars);
    return result;
}

} // namespace

extern "C" JNIEXPORT jlong JNICALL
Java_org_livefacetracker_demo_TrackerNative_create(JNIEnv*, jobject) {
    return reinterpret_cast<jlong>(new live_face_tracker::Tracker());
}

extern "C" JNIEXPORT void JNICALL
Java_org_livefacetracker_demo_TrackerNative_destroy(JNIEnv*, jobject, jlong handle) {
    delete reinterpret_cast<live_face_tracker::Tracker*>(handle);
}

extern "C" JNIEXPORT jboolean JNICALL
Java_org_livefacetracker_demo_TrackerNative_loadCascade(JNIEnv* env, jobject, jlong handle, jstring path) {
    auto* tracker = reinterpret_cast<live_face_tracker::Tracker*>(handle);
    if (!tracker) {
        return JNI_FALSE;
    }

    return tracker->loadCascade(toString(env, path)) ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT jintArray JNICALL
Java_org_livefacetracker_demo_TrackerNative_detectNv21(
    JNIEnv* env,
    jobject,
    jlong handle,
    jbyteArray nv21,
    jint width,
    jint height,
    jdouble scale,
    jboolean detectMotion
) {
    auto* tracker = reinterpret_cast<live_face_tracker::Tracker*>(handle);
    if (!tracker || !nv21 || width <= 0 || height <= 0) {
        return env->NewIntArray(0);
    }

    const int expected_size = width * height * 3 / 2;
    if (env->GetArrayLength(nv21) < expected_size) {
        return env->NewIntArray(0);
    }

    std::vector<jbyte> buffer(expected_size);
    env->GetByteArrayRegion(nv21, 0, expected_size, buffer.data());

    cv::Mat yuv(height + height / 2, width, CV_8UC1, buffer.data());
    cv::Mat bgr;
    cv::cvtColor(yuv, bgr, cv::COLOR_YUV2BGR_NV21);

    live_face_tracker::DetectionOptions options;
    options.scale = scale;
    options.detect_motion = detectMotion == JNI_TRUE;

    const auto result = tracker->detect(bgr, options);
    const int item_count = static_cast<int>((result.faces.size() + result.motion_boxes.size()) * 5);
    jintArray output = env->NewIntArray(item_count);
    std::vector<jint> values;
    values.reserve(item_count);

    for (const auto& face : result.faces) {
        values.insert(values.end(), {0, face.x, face.y, face.width, face.height});
    }

    for (const auto& motion : result.motion_boxes) {
        values.insert(values.end(), {1, motion.x, motion.y, motion.width, motion.height});
    }

    env->SetIntArrayRegion(output, 0, item_count, values.data());
    return output;
}
