#import "ViewController.h"

#include "live_face_tracker/tracker.hpp"

#import <AVFoundation/AVFoundation.h>

#include <opencv2/imgproc.hpp>

@interface DetectionOverlayView : UIView

@property(nonatomic, assign) CGSize frameSize;
@property(nonatomic, strong) NSArray<NSValue*>* faceRects;
@property(nonatomic, strong) NSArray<NSValue*>* motionRects;

@end

@implementation DetectionOverlayView

- (instancetype)initWithFrame:(CGRect)frame {
    self = [super initWithFrame:frame];
    if (self) {
        self.backgroundColor = UIColor.clearColor;
        self.frameSize = CGSizeMake(1, 1);
        self.faceRects = @[];
        self.motionRects = @[];
    }
    return self;
}

- (void)drawRect:(CGRect)rect {
    (void)rect;
    CGContextRef context = UIGraphicsGetCurrentContext();
    if (!context) {
        return;
    }

    CGFloat scale = MIN(self.bounds.size.width / self.frameSize.width, self.bounds.size.height / self.frameSize.height);
    CGFloat dx = (self.bounds.size.width - self.frameSize.width * scale) * 0.5;
    CGFloat dy = (self.bounds.size.height - self.frameSize.height * scale) * 0.5;

    void (^drawRects)(NSArray<NSValue*>*, UIColor*) = ^(NSArray<NSValue*>* rects, UIColor* color) {
        CGContextSetStrokeColorWithColor(context, color.CGColor);
        CGContextSetLineWidth(context, 3.0);
        for (NSValue* value in rects) {
            CGRect source = value.CGRectValue;
            CGRect mapped = CGRectMake(
                dx + source.origin.x * scale,
                dy + source.origin.y * scale,
                source.size.width * scale,
                source.size.height * scale
            );
            CGContextStrokeRect(context, mapped);
        }
    };

    drawRects(self.faceRects, [UIColor colorWithRed:0.16 green:0.86 blue:0.35 alpha:1.0]);
    drawRects(self.motionRects, [UIColor colorWithRed:0.27 green:0.67 blue:1.0 alpha:1.0]);
}

@end

@interface ViewController () <AVCaptureVideoDataOutputSampleBufferDelegate>

@property(nonatomic, strong) AVCaptureSession* session;
@property(nonatomic, strong) AVCaptureVideoPreviewLayer* previewLayer;
@property(nonatomic, strong) DetectionOverlayView* overlayView;
@property(nonatomic, strong) UILabel* statusLabel;
@property(nonatomic, assign) live_face_tracker::Tracker* tracker;
@property(nonatomic, assign) BOOL cascadeLoaded;

@end

@implementation ViewController

- (void)viewDidLoad {
    [super viewDidLoad];
    self.view.backgroundColor = UIColor.blackColor;

    self.tracker = new live_face_tracker::Tracker();
    self.cascadeLoaded = [self loadCascade];

    self.overlayView = [[DetectionOverlayView alloc] initWithFrame:self.view.bounds];
    self.overlayView.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;

    self.statusLabel = [[UILabel alloc] initWithFrame:CGRectMake(16, 44, self.view.bounds.size.width - 32, 28)];
    self.statusLabel.autoresizingMask = UIViewAutoresizingFlexibleWidth;
    self.statusLabel.textColor = UIColor.whiteColor;
    self.statusLabel.font = [UIFont systemFontOfSize:14 weight:UIFontWeightSemibold];
    self.statusLabel.text = self.cascadeLoaded ? @"Ready" : @"Missing haarcascade_frontalface_default.xml";

    [self.view addSubview:self.overlayView];
    [self.view addSubview:self.statusLabel];

    [self requestCameraAndStart];
}

- (void)viewDidLayoutSubviews {
    [super viewDidLayoutSubviews];
    self.previewLayer.frame = self.view.bounds;
}

- (void)dealloc {
    [self.session stopRunning];
    delete self.tracker;
}

- (BOOL)loadCascade {
    NSString* path = [NSBundle.mainBundle pathForResource:@"haarcascade_frontalface_default" ofType:@"xml"];
    if (!path) {
        return NO;
    }
    return self.tracker->loadCascade(path.UTF8String);
}

- (void)requestCameraAndStart {
    AVAuthorizationStatus status = [AVCaptureDevice authorizationStatusForMediaType:AVMediaTypeVideo];
    if (status == AVAuthorizationStatusAuthorized) {
        [self startCamera];
        return;
    }

    [AVCaptureDevice requestAccessForMediaType:AVMediaTypeVideo completionHandler:^(BOOL granted) {
        if (granted) {
            dispatch_async(dispatch_get_main_queue(), ^{
                [self startCamera];
            });
        }
    }];
}

- (void)startCamera {
    self.session = [[AVCaptureSession alloc] init];
    self.session.sessionPreset = AVCaptureSessionPreset640x480;

    AVCaptureDevice* camera = [AVCaptureDevice defaultDeviceWithMediaType:AVMediaTypeVideo];
    NSError* error = nil;
    AVCaptureDeviceInput* input = [AVCaptureDeviceInput deviceInputWithDevice:camera error:&error];
    if (!input || error) {
        self.statusLabel.text = @"Camera unavailable";
        return;
    }

    if ([self.session canAddInput:input]) {
        [self.session addInput:input];
    }

    AVCaptureVideoDataOutput* output = [[AVCaptureVideoDataOutput alloc] init];
    output.videoSettings = @{(NSString*)kCVPixelBufferPixelFormatTypeKey: @(kCVPixelFormatType_32BGRA)};
    output.alwaysDiscardsLateVideoFrames = YES;
    dispatch_queue_t queue = dispatch_queue_create("org.livefacetracker.frames", DISPATCH_QUEUE_SERIAL);
    [output setSampleBufferDelegate:self queue:queue];

    if ([self.session canAddOutput:output]) {
        [self.session addOutput:output];
    }

    self.previewLayer = [AVCaptureVideoPreviewLayer layerWithSession:self.session];
    self.previewLayer.videoGravity = AVLayerVideoGravityResizeAspect;
    self.previewLayer.frame = self.view.bounds;
    [self.view.layer insertSublayer:self.previewLayer atIndex:0];

    [self.session startRunning];
}

- (void)captureOutput:(AVCaptureOutput*)output didOutputSampleBuffer:(CMSampleBufferRef)sampleBuffer fromConnection:(AVCaptureConnection*)connection {
    (void)output;
    (void)connection;
    if (!self.cascadeLoaded || !self.tracker) {
        return;
    }

    CVImageBufferRef imageBuffer = CMSampleBufferGetImageBuffer(sampleBuffer);
    CVPixelBufferLockBaseAddress(imageBuffer, kCVPixelBufferLock_ReadOnly);

    const int width = static_cast<int>(CVPixelBufferGetWidth(imageBuffer));
    const int height = static_cast<int>(CVPixelBufferGetHeight(imageBuffer));
    const size_t stride = CVPixelBufferGetBytesPerRow(imageBuffer);
    void* baseAddress = CVPixelBufferGetBaseAddress(imageBuffer);

    cv::Mat bgra(height, width, CV_8UC4, baseAddress, stride);
    cv::Mat bgr;
    cv::cvtColor(bgra, bgr, cv::COLOR_BGRA2BGR);

    live_face_tracker::DetectionOptions options;
    options.scale = 0.5;
    options.detect_motion = true;
    const auto result = self.tracker->detect(bgr, options);

    NSMutableArray<NSValue*>* faces = [NSMutableArray arrayWithCapacity:result.faces.size()];
    for (const auto& face : result.faces) {
        [faces addObject:[NSValue valueWithCGRect:CGRectMake(face.x, face.y, face.width, face.height)]];
    }

    NSMutableArray<NSValue*>* motion = [NSMutableArray arrayWithCapacity:result.motion_boxes.size()];
    for (const auto& box : result.motion_boxes) {
        [motion addObject:[NSValue valueWithCGRect:CGRectMake(box.x, box.y, box.width, box.height)]];
    }

    CVPixelBufferUnlockBaseAddress(imageBuffer, kCVPixelBufferLock_ReadOnly);

    dispatch_async(dispatch_get_main_queue(), ^{
        self.overlayView.frameSize = CGSizeMake(width, height);
        self.overlayView.faceRects = faces;
        self.overlayView.motionRects = motion;
        [self.overlayView setNeedsDisplay];
        self.statusLabel.text = [NSString stringWithFormat:@"faces: %lu | motion: %lu", (unsigned long)faces.count, (unsigned long)motion.count];
    });
}

@end
